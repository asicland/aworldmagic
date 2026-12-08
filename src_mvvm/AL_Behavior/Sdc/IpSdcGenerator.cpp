#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Sdc/IpSdcGenerator.h>

namespace
{
    // Regular expressions of the Python reference implementation. The names follow the
    // Python local variable names so that both sides stay easy to compare.
    // Added: 13.09.2026
    const QRegularExpression reWhitespace(QStringLiteral(R"(\s+)"));
    const QRegularExpression reGetObject(QStringLiteral(R"(\[(get_pins|get_pin|get_ports|get_port|get_cell|get_cells)\s+([^\]]+)\])"));
    const QRegularExpression reGetPinsBlock(QStringLiteral(R"(\[get_pins\s+([^\]]+)\])"));
    const QRegularExpression reGetPortsBlock(QStringLiteral(R"(\[get_ports\s+([^\]]+)\])"));
    const QRegularExpression reGetClocksBlock(QStringLiteral(R"(\[get_clocks\s+([^\]]+)\])"));
    const QRegularExpression reGetCellsBlock(QStringLiteral(R"(\[get_cells\s+([^\]]+)\])"));
    const QRegularExpression reNameFlag(QStringLiteral(R"(-name\s+(\S+))"));
    const QRegularExpression reGenClockTarget(QStringLiteral(R"(create_generated_clock\s+\[(get_pins|get_ports)\s+([^\]]+)\])"));
    const QRegularExpression reFlagValue(QStringLiteral(R"(-(\w+)(?:\s+(\[[^\]]+\]|\S+))?)"));
    const QRegularExpression reAnyGetBlock(QStringLiteral(R"(\[(get_ports|get_pins|get_clocks|get_cells)\s+([^\]]+)\])"));
    const QRegularExpression reGroupPlain(QStringLiteral(R"(-group\s+(\{[^}]+\}|[^\s\[\]-]+))"));
    const QRegularExpression reFromClocks(QStringLiteral(R"(-from\s+\[get_clocks\s+([^\]]+)\])"));
    const QRegularExpression reToClocksCells(QStringLiteral(R"(-to\s+\[(?:get_clocks|get_cells)\s+([^\]]+)\])"));
    const QRegularExpression reThroughClocksCells(QStringLiteral(R"(-through\s+\[(?:get_clocks|get_cells)\s+([^\]]+)\])"));
    const QRegularExpression reFromToIsolated(QStringLiteral(R"((?<!\S)-(from|to)(?!\S))"));
    const QRegularExpression rePortsOrPinsBlock(QStringLiteral(R"(\[(get_ports|get_port|get_pins)\s+([^\]]+)\])"));
    const QRegularExpression rePortsOrPinsBraced(QStringLiteral(R"(\[(get_ports|get_port|get_pins)\s+\{([^}]+)\}\])"));
    const QRegularExpression rePortsOrPinsUnbraced(QStringLiteral(R"(\[(get_ports|get_port|get_pins)\s+([^\]\{]+)\])"));
    const QRegularExpression rePortObjectLoose(QStringLiteral(R"(\[\s*(get_port|get_ports)\s+[^\]]+\])"));
    const QRegularExpression reFromTo(QStringLiteral(R"(-(from|to))"));
    const QRegularExpression rePinObjectLoose(QStringLiteral(R"(\[\s*get_pins\s+[^\]]+\])"));
    const QRegularExpression reBracedGroup(QStringLiteral(R"(\{([^}]+)\})"));

    /*!
     * Splits a text on runs of whitespace, dropping empty parts like Python str.split().
     * Added: 13.09.2026
     *
     * @param [in] text Text to split.
     *
     * @return The non empty whitespace separated tokens.
     */
    QStringList SplitOnWhitespace(const QString& text)
    {
        return text.split(reWhitespace, Qt::SkipEmptyParts);
    }

    /*!
     * Returns the first whitespace separated token, i.e. the SDC command name.
     * Added: 13.09.2026
     *
     * @param [in] text Already trimmed SDC line.
     *
     * @return The command name, empty when the text holds no token.
     */
    QString FirstToken(const QString& text)
    {
        const QStringList tokens = SplitOnWhitespace(text);
        return tokens.isEmpty() ? QString() : tokens.first();
    }

    /*!
     * Removes any of the given characters from both ends, like Python str.strip(chars).
     * Added: 13.09.2026
     *
     * @param [in] text  Text to strip.
     * @param [in] chars Set of characters to remove from the head and the tail.
     *
     * @return The stripped text.
     */
    QString StripChars(const QString& text, const QString& chars)
    {
        qsizetype first = 0;
        qsizetype last = text.size();
        while (first < last && chars.contains(text.at(first)))
            ++first;
        while (last > first && chars.contains(text.at(last - 1)))
            --last;
        return text.mid(first, last - first);
    }

    /*!
     * Replaces every non overlapping match of a pattern by the result of a callback.
     * Added: 13.09.2026
     *
     * QRegularExpression has no equivalent of the Python re.sub() repl function, so the
     * scan is done manually. Replacements are never rescanned, matching re.sub().
     *
     * @param [in] pattern  Pattern to search for.
     * @param [in] input    Text to rewrite.
     * @param [in] replacer Callback returning the replacement of one match.
     *
     * @return The rewritten text.
     */
    QString ReplaceWithCallback(
        const QRegularExpression& pattern,
        const QString& input,
        const std::function<QString(const QRegularExpressionMatch&)>& replacer)
    {
        QString out;
        qsizetype lastPos = 0;
        for (auto it = pattern.globalMatch(input); it.hasNext();)
        {
            const QRegularExpressionMatch match = it.next();
            out.append(input.mid(lastPos, match.capturedStart(0) - lastPos));
            out.append(replacer(match));
            lastPos = match.capturedEnd(0);
        }
        out.append(input.mid(lastPos));
        return out;
    }

    /*!
     * Tells whether a parsed create_generated_clock flag exists and carries a value.
     * Added: 13.09.2026
     *
     * Equivalent of the Python "'key' in result_parse and result_parse['key'] is not None".
     *
     * @param [in] parsed Map returned by ParseGeneratedClockBlock().
     * @param [in] key    Flag name without the leading dash.
     *
     * @return True when the flag is present with a value.
     */
    bool HasFlagValue(const QVariantMap& parsed, const QString& key)
    {
        const auto it = parsed.constFind(key);
        return it != parsed.constEnd() && it.value().isValid();
    }
}

namespace AL_Behavior
{
    namespace Sdc
    {
        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::Generate()
        // Date: 13.09.2026
        // Static entry point, runs the whole pipeline on a throw away instance (see header).
        //---------------------------------------------------------------------------------
        GenerateResult IpSdcGenerator::Generate(const QString& originAbsPath, const QString& outAbsPath)
        {
            IpSdcGenerator generator(originAbsPath, outAbsPath);
            return generator.Run();
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::IpSdcGenerator()
        // Date: 13.09.2026
        // Binds the generator to one input / output file pair (see header).
        //---------------------------------------------------------------------------------
        IpSdcGenerator::IpSdcGenerator(const QString& originAbsPath, const QString& outAbsPath)
            : _OriginFile(originAbsPath)
            , _OutFile(outAbsPath)
        {
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::Run()
        // Date: 13.09.2026
        // Executes the pipeline in the same order as the Python generate() and writes the
        // resulting lines joined by '\n'. The Python generate() calls
        // variable_names_required() twice, the first call being a no-op bug; only one call
        // is made here.
        //---------------------------------------------------------------------------------
        GenerateResult IpSdcGenerator::Run()
        {
            GenerateResult result;

            if (!VariableNamesRequired())
            {
                result.ErrorMessage = QStringLiteral(
                    "SDC generation is not supported for output file '%1': the file name matches none of the known IP modules.")
                    .arg(_OutFile);
                result.InfoLines = _InfoLines;
                return result;
            }

            result.IpName = _IpVariables.Name;

            QString readError;
            if (!ReadFlatten(readError))
            {
                result.ErrorMessage = readError;
                result.InfoLines = _InfoLines;
                return result;
            }

            _FlattenLines = Header() + _FlattenLines;
            RemoveCommands();
            ExtractSdcAllCommand();
            SetIdealNetwork();
            CreateClock();
            CreateGeneratedClock();
            SetClockGroups();
            UpdateExtractSdcAllCommand();
            SetFalsePath();
            SetMulticyclePath();
            SizeofCollection();
            SetCaseAnalysis();
            GetClocksRuleFinalize();

            const QFileInfo outInfo(_OutFile);
            const QDir outDir = outInfo.absoluteDir();
            if (!outDir.exists() && !outDir.mkpath(QStringLiteral(".")))
            {
                result.ErrorMessage = QStringLiteral("Cannot create output directory '%1'.").arg(outDir.absolutePath());
                result.InfoLines = _InfoLines;
                return result;
            }

            QFile outFile(_OutFile);
            // No QIODevice::Text here: the generated SDC is consumed by Linux hosted EDA
            // tools, so line endings must stay LF on every platform.
            if (!outFile.open(QIODevice::WriteOnly | QIODevice::Truncate))
            {
                result.ErrorMessage = QStringLiteral("Cannot write SDC file '%1': %2")
                    .arg(_OutFile, outFile.errorString());
                result.InfoLines = _InfoLines;
                return result;
            }

            {
                QTextStream stream(&outFile);
                stream << _FlattenLines.join(QLatin1Char('\n'));
            }
            outFile.close();

            _InfoLines.append(QStringLiteral("IP SDC location: %1").arg(QFileInfo(_OriginFile).absoluteFilePath()));
            _InfoLines.append(QStringLiteral("IP %1 clock info:").arg(_IpVariables.Name));
            for (const ClockLogEntry& entry : _PrettyPrintClockIpInfo)
            {
                _InfoLines.append(
                    QStringLiteral("  ") + entry.Original.leftJustified(30) + QStringLiteral("- ") + entry.Variable);
            }
            _InfoLines.append(QStringLiteral("%1 SDC generated: %2")
                .arg(_IpVariables.Name, QFileInfo(_OutFile).absoluteFilePath()));

            result.Success = true;
            result.InfoLines = _InfoLines;
            return result;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::VariableNamesRequired()
        // Date: 13.09.2026
        // Resolves the IP variable names from the lower cased output path, keeping the
        // module table and the lookup order of the Python implementation.
        //---------------------------------------------------------------------------------
        bool IpSdcGenerator::VariableNamesRequired()
        {
            struct ModuleEntry
            {
                const char* Key;
                const char* Hier;
                const char* Pclk;
                const char* Uclk;
                const char* Id;
                const char* Name;
            };

            static const ModuleEntry modules[] = {
                { "alclgpio0100", "GPIO_HIER", "GPIO_PCLK", "GPIO_UCLK", "GPIO_ID", "GPIO" },
                { "alcluart0100", "UART_HIER", "UART_PCLK", "UART_UCLK", "UART_ID", "UART" },
                { "alcldma0100",  "DMA_HIER",  "DMA_PCLK",  "DMA_UCLK",  "DMA_ID",  "DMA"  },
                { "alclspi0100",  "SPI_HIER",  "SPI_PCLK",  "SPI_UCLK",  "SPI_ID",  "SPI"  },
                { "alclqspi0100", "QSPI_HIER", "QSPI_PCLK", "QSPI_UCLK", "QSPI_ID", "QSPI" },
            };

            const QString outFileName = _OutFile.toLower();
            for (const ModuleEntry& entry : modules)
            {
                if (!outFileName.contains(QLatin1String(entry.Key)))
                    continue;

                _IpVariables.Hier = QString::fromLatin1(entry.Hier);
                _IpVariables.Pclk = QString::fromLatin1(entry.Pclk);
                _IpVariables.Uclk = QString::fromLatin1(entry.Uclk);
                _IpVariables.Id = QString::fromLatin1(entry.Id);
                _IpVariables.Name = QString::fromLatin1(entry.Name);
                return true;
            }

            AddWarning(QStringLiteral("No matching module found in output file name: %1").arg(outFileName));
            return false;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::Header()
        // Date: 13.09.2026
        // Builds the banner block. The last entry keeps the trailing newline of the Python
        // version so that joining with '\n' yields one blank line after the banner.
        //---------------------------------------------------------------------------------
        QStringList IpSdcGenerator::Header() const
        {
            QStringList header;
            header.append(QStringLiteral("# Auto generated script"));
            header.append(QStringLiteral("# Dev: Tony Do"));
            header.append(QStringLiteral("# Date: %1")
                .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"))));
            header.append(QStringLiteral("# Email: vanhuong.do@asicland.com"));
            header.append(QStringLiteral("# SD team - SoC Division - ASICLAND Co., Ltd\n"));
            return header;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::ReadFlatten()
        // Date: 13.09.2026
        // Reads the input SDC, dropping blank lines and joining backslash continuations
        // into single logical lines. A dangling continuation at end of file is discarded,
        // exactly like the Python version.
        //---------------------------------------------------------------------------------
        bool IpSdcGenerator::ReadFlatten(QString& errorMessage)
        {
            QFile file(_OriginFile);
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            {
                errorMessage = QStringLiteral("Cannot read origin SDC file '%1': %2")
                    .arg(_OriginFile, file.errorString());
                return false;
            }

            QStringList flattened;
            QString current;
            QTextStream stream(&file);
            while (!stream.atEnd())
            {
                const QString stripped = stream.readLine().trimmed();
                if (stripped.isEmpty())
                    continue;

                if (stripped.endsWith(QLatin1Char('\\')))
                {
                    current.append(stripped.left(stripped.size() - 1));
                    current.append(QLatin1Char(' '));
                }
                else
                {
                    current.append(stripped);
                    flattened.append(current);
                    current.clear();
                }
            }

            _FlattenLines = flattened;
            return true;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::RemoveCommands()
        // Date: 13.09.2026
        // Drops the constraint commands that are owned by the SoC level SDC and must not be
        // inherited from the IP local SDC.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::RemoveCommands()
        {
            static const QStringList removeCmds = {
                QStringLiteral("set_clock_uncertainty"),
                QStringLiteral("set_clock_transition"),
                QStringLiteral("set_input_delay"),
                QStringLiteral("set_output_delay"),
                QStringLiteral("set_driving_cell"),
                QStringLiteral("set_load"),
                QStringLiteral("set_max_fanout"),
                QStringLiteral("set_operating_conditions"),
                QStringLiteral("set_wire_load_mode"),
                QStringLiteral("reset_design"),
                QStringLiteral("set_clock_latency"),
                QStringLiteral("set_propagated_clock"),
                QStringLiteral("remove_propagated_clock")
            };

            QStringList filteredLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    filteredLines.append(line);
                    continue;
                }

                if (!removeCmds.contains(FirstToken(stripped)))
                    filteredLines.append(line);
            }

            _FlattenLines = filteredLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::ExtractSdcAllCommand()
        // Date: 13.09.2026
        // Rewrites every get_pin(s) / get_port(s) / get_cell(s) object of the generic
        // commands into [get_pins ${IP_HIER}<object>]. Clock and path commands are handled
        // by their own dedicated steps and are skipped here.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::ExtractSdcAllCommand()
        {
            static const QStringList skipUpdate = {
                QStringLiteral("create_clock"),
                QStringLiteral("create_generated_clock"),
                QStringLiteral("set_clock_groups"),
                QStringLiteral("set_case_analysis"),
                QStringLiteral("sizeof_collection"),
                QStringLiteral("set_multicycle_path"),
                QStringLiteral("set_false_path"),
                QStringLiteral("set_ideal_network")
            };

            QStringList updatedLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty())
                {
                    updatedLines.append(line);
                    continue;
                }

                if (skipUpdate.contains(FirstToken(stripped)))
                {
                    updatedLines.append(line);
                    continue;
                }

                if (line.contains(QLatin1String("sizeof_collection")))
                {
                    updatedLines.append(line);
                    continue;
                }

                // Python iterates the matches of the original line but rewrites a separate
                // buffer with plain string replacement, so a repeated object expression is
                // rewritten on all of its occurrences.
                QString updatedLine = line;
                for (auto it = reGetObject.globalMatch(line); it.hasNext();)
                {
                    const QRegularExpressionMatch match = it.next();
                    QString val = match.captured(2).trimmed();
                    val.remove(QLatin1Char('{'));
                    val.remove(QLatin1Char('}'));
                    updatedLine.replace(
                        match.captured(0),
                        QStringLiteral("[get_pins ${%1}%2]").arg(_IpVariables.Hier, val));
                }
                updatedLines.append(updatedLine);
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::SetIdealNetwork()
        // Date: 13.09.2026
        // Port based ideal networks have no meaning once the IP is instantiated, so those
        // lines are dropped. Pin based ones only get the ${IP_HIER} prefix.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::SetIdealNetwork()
        {
            const QString& ipHier = _IpVariables.Hier;

            QStringList filteredLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    filteredLines.append(line);
                    continue;
                }

                if (FirstToken(stripped) != QLatin1String("set_ideal_network"))
                {
                    filteredLines.append(line);
                    continue;
                }

                if (line.contains(QLatin1String("get_port")))
                    continue;

                if (line.contains(QLatin1String("get_pin")))
                {
                    filteredLines.append(ReplaceWithCallback(reGetPinsBlock, line,
                        [&ipHier](const QRegularExpressionMatch& match)
                        {
                            return QStringLiteral("[get_pins ${%1}%2]").arg(ipHier, match.captured(1).trimmed());
                        }));
                    continue;
                }

                filteredLines.append(line);
            }

            _FlattenLines = filteredLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::CreateClock()
        // Date: 13.09.2026
        // The SoC level SDC owns the primary clocks, so the IP create_clock lines are
        // removed. Their name / port pair is recorded in _ClockIpInfo and is used by the
        // later steps to translate references into the generated ${IP}_<CLK>_NAME and
        // ${IP}_<CLK>_OBJ variables.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::CreateClock()
        {
            QStringList output;
            int createClockNum = 0;

            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    output.append(line);
                    continue;
                }

                if (!stripped.startsWith(QLatin1String("create_clock")))
                {
                    output.append(line);
                    continue;
                }

                const QRegularExpressionMatch nameMatch = reNameFlag.match(line);
                const QRegularExpressionMatch portsMatch = reGetPortsBlock.match(line);
                if (!nameMatch.hasMatch())
                {
                    // Python would raise on clock_name.upper(); the line is dropped instead.
                    AddWarning(QStringLiteral("create_clock without -name is ignored: %1").arg(stripped));
                    continue;
                }

                const QString clockName = nameMatch.captured(1);
                const QString portName = portsMatch.hasMatch() ? portsMatch.captured(1) : QString();
                if (!portsMatch.hasMatch())
                    AddWarning(QStringLiteral("create_clock without [get_ports ...] object: %1").arg(stripped));

                const QString newObj = _IpVariables.Name + QStringLiteral("_") + clockName.toUpper() + QStringLiteral("_OBJ");
                const QString newName = _IpVariables.Name + QStringLiteral("_") + clockName.toUpper() + QStringLiteral("_NAME");

                QVariantMap clockEntry;
                clockEntry.insert(QStringLiteral("old_name"), clockName);
                clockEntry.insert(QStringLiteral("old_obj"), portName);
                clockEntry.insert(QStringLiteral("new_name"), newName);
                clockEntry.insert(QStringLiteral("new_obj"), newObj);
                _ClockIpInfo.insert(QString::number(createClockNum), clockEntry);

                if (!_ClockIpInfo.contains(portName))
                    _ClockIpInfo.insert(portName, newObj);
                _ClockIpInfo.insert(clockName, newName);
                _ClockIpInfo.insert(clockName + QStringLiteral("_type"), QStringLiteral("create_clock"));

                RecordClockLog(newObj, portName);
                RecordClockLog(newName, clockName);
                ++createClockNum;
            }

            _FlattenLines = output;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::ParseGeneratedClockBlock()
        // Date: 13.09.2026
        // Splits one create_generated_clock command into its target and its flag values
        // (see header for the key layout).
        //---------------------------------------------------------------------------------
        QVariantMap IpSdcGenerator::ParseGeneratedClockBlock(const QString& block) const
        {
            QVariantMap result;

            const QRegularExpressionMatch targetMatch = reGenClockTarget.match(block);
            if (targetMatch.hasMatch())
            {
                result.insert(QStringLiteral("target_type"), targetMatch.captured(1));
                result.insert(QStringLiteral("target"), targetMatch.captured(2));
            }
            else
            {
                result.insert(QStringLiteral("target_type"), QVariant());
                result.insert(QStringLiteral("target"), QVariant());
            }

            for (auto it = reFlagValue.globalMatch(block); it.hasNext();)
            {
                const QRegularExpressionMatch match = it.next();
                // A flag without value stays an invalid QVariant, mirroring the Python None.
                if (match.capturedStart(2) < 0)
                    result.insert(match.captured(1), QVariant());
                else
                    result.insert(match.captured(1), match.captured(2).trimmed());
            }

            return result;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::CreateGeneratedClock()
        // Date: 13.09.2026
        // Rebuilds every create_generated_clock against the SoC hierarchy: the target
        // becomes a pin below ${IP_HIER}, the clock name gets the ${IP_ID} prefix and the
        // source / master references are translated through _ClockIpInfo.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::CreateGeneratedClock()
        {
            static const QString generatedClockFormatWithMaster = QStringLiteral(
                "create_generated_clock [get_pins %1] -name %2 %3-source [get_pins $%4] -master [get_clocks $%5] %6");
            static const QString generatedClockFormatNoMaster = QStringLiteral(
                "create_generated_clock [get_pins %1] -name %2 %3-source [get_pins $%4] %5");

            QStringList output;

            // Python keeps match_master in the enclosing function scope and one branch never
            // resets it, so a command without -master / -master_clock silently reuses the
            // match of a previous command. The declaration outside the loop reproduces that.
            QRegularExpressionMatch matchMaster;

            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    output.append(line);
                    continue;
                }

                if (!stripped.startsWith(QLatin1String("create_generated_clock")))
                {
                    output.append(line);
                    continue;
                }

                const QRegularExpressionMatch nameGeneratedMatch = reNameFlag.match(line);
                if (!nameGeneratedMatch.hasMatch())
                {
                    // Python would raise on None + "_type"; the line is dropped instead.
                    AddWarning(QStringLiteral("create_generated_clock without -name is ignored: %1").arg(stripped));
                    continue;
                }

                _ClockIpInfo.insert(
                    nameGeneratedMatch.captured(1) + QStringLiteral("_type"),
                    QStringLiteral("create_generated_clock"));

                const QVariantMap resultParse = ParseGeneratedClockBlock(line);
                const QString targetType = resultParse.value(QStringLiteral("target_type")).toString();
                const QString target = resultParse.value(QStringLiteral("target")).toString();

                if (!HasFlagValue(resultParse, QStringLiteral("name"))
                    || !HasFlagValue(resultParse, QStringLiteral("source")))
                {
                    // Python would raise a KeyError on the missing flag.
                    AddWarning(QStringLiteral("create_generated_clock without -name / -source value is ignored: %1")
                        .arg(stripped));
                    continue;
                }

                const QString parsedName = resultParse.value(QStringLiteral("name")).toString();
                const QString parsedSource = resultParse.value(QStringLiteral("source")).toString();

                const QString divideByValue = resultParse.value(QStringLiteral("divide_by")).toString();
                const QString divideByPart = divideByValue.isEmpty()
                    ? QString()
                    : QStringLiteral("-divide_by %1 ").arg(divideByValue);

                const QString targetNew = QStringLiteral("${%1}%2").arg(_IpVariables.Hier, target);
                const QString nameUpdate = QStringLiteral("${%1}%2").arg(_IpVariables.Id, parsedName);

                if (targetType == QLatin1String("get_pins"))
                {
                    QString sourceUpdate = parsedSource;
                    const QRegularExpressionMatch matchSource = reAnyGetBlock.match(parsedSource);
                    if (matchSource.hasMatch())
                    {
                        const QString sourceValue = matchSource.captured(2).trimmed();
                        if (!HasClockInfo(sourceValue))
                        {
                            AddWarning(QStringLiteral("create_generated_clock source '%1' has no create_clock mapping: %2")
                                .arg(sourceValue, stripped));
                        }
                        sourceUpdate = ClockInfo(sourceValue);
                    }

                    if (HasFlagValue(resultParse, QStringLiteral("master")))
                    {
                        matchMaster = reAnyGetBlock.match(resultParse.value(QStringLiteral("master")).toString());
                    }
                    else if (HasFlagValue(resultParse, QStringLiteral("master_clock")))
                    {
                        matchMaster = reAnyGetBlock.match(resultParse.value(QStringLiteral("master_clock")).toString());
                    }
                    else
                    {
                        matchMaster = QRegularExpressionMatch();
                    }

                    if (matchMaster.hasMatch())
                    {
                        // Python does not trim this capture, unlike the source lookup above.
                        const QString masterValue = matchMaster.captured(2);
                        if (!HasClockInfo(masterValue))
                        {
                            AddWarning(QStringLiteral("create_generated_clock master '%1' has no create_clock mapping: %2")
                                .arg(masterValue, stripped));
                        }
                        output.append(generatedClockFormatWithMaster
                            .arg(targetNew, nameUpdate, divideByPart, sourceUpdate, ClockInfo(masterValue),
                                QStringLiteral("-add")));
                    }
                    else
                    {
                        output.append(generatedClockFormatNoMaster
                            .arg(targetNew, nameUpdate, divideByPart, sourceUpdate, QStringLiteral("-add")));
                    }
                }
                else if (targetType == QLatin1String("get_ports"))
                {
                    const QRegularExpressionMatch matchSource = reAnyGetBlock.match(parsedSource);
                    if (!matchSource.hasMatch())
                    {
                        // Python appends nothing in this case, the constraint is dropped.
                        AddWarning(QStringLiteral("create_generated_clock with an unparsable -source is dropped: %1")
                            .arg(stripped));
                        continue;
                    }

                    const QString sourceValue = matchSource.captured(2).trimmed();
                    const QString tail = line.contains(QLatin1String("invert"))
                        ? QStringLiteral("-add -comb -invert")
                        : QStringLiteral("-add -comb");

                    if (HasClockInfo(sourceValue))
                    {
                        const QString sourceUpdate = ClockInfo(sourceValue);
                        const QString masterUpdate =
                            StripChars(sourceUpdate, QStringLiteral("_OBJ")) + QStringLiteral("_NAME");
                        output.append(generatedClockFormatWithMaster
                            .arg(targetNew, nameUpdate, divideByPart, sourceUpdate, masterUpdate, tail));
                    }
                    else
                    {
                        const QString sourceUpdate =
                            QStringLiteral("{%1}%2").arg(_IpVariables.Hier, sourceValue);
                        QString masterUpdate = _IpVariables.Id;

                        if (HasFlagValue(resultParse, QStringLiteral("master")))
                        {
                            matchMaster = reAnyGetBlock.match(resultParse.value(QStringLiteral("master")).toString());
                        }
                        else if (HasFlagValue(resultParse, QStringLiteral("master_clock")))
                        {
                            const QString masterClockValue = resultParse.value(QStringLiteral("master_clock")).toString();
                            matchMaster = reAnyGetBlock.match(masterClockValue);
                            if (!matchMaster.hasMatch())
                                masterUpdate = QStringLiteral("{%1}%2").arg(_IpVariables.Id, masterClockValue);
                        }
                        // Python leaves match_master untouched when neither flag is present,
                        // so the previous command's match leaks in; see the declaration above.

                        if (matchMaster.hasMatch())
                        {
                            masterUpdate = QStringLiteral("{%1}%2")
                                .arg(_IpVariables.Id, matchMaster.captured(2).trimmed());
                        }

                        output.append(generatedClockFormatWithMaster
                            .arg(targetNew, nameUpdate, divideByPart, sourceUpdate, masterUpdate, tail));
                    }
                }
                else
                {
                    // Neither get_pins nor get_ports target: Python drops the line.
                    AddWarning(QStringLiteral("create_generated_clock with an unsupported target is dropped: %1")
                        .arg(stripped));
                }
            }

            _FlattenLines = output;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::SetClockGroups()
        // Date: 13.09.2026
        // Maps every clock referenced by set_clock_groups to its generated variable, and
        // prefixes the still unknown ones with ${IP_ID}. Both the [get_clocks ...] objects
        // and the bare -group arguments are handled.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::SetClockGroups()
        {
            QStringList output;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    output.append(line);
                    continue;
                }

                if (!stripped.startsWith(QLatin1String("set_clock_groups")))
                {
                    output.append(line);
                    continue;
                }

                QString updatedLine = ReplaceWithCallback(reGetClocksBlock, line,
                    [this](const QRegularExpressionMatch& match)
                    {
                        const QString clkName = StripChars(match.captured(1).trimmed(), QStringLiteral("{|}"));
                        if (HasClockInfo(clkName))
                            return QStringLiteral("[get_clocks $%1]").arg(ClockInfo(clkName));
                        return QStringLiteral("[get_clocks ${%1}%2]").arg(_IpVariables.Id, clkName);
                    });

                updatedLine = ReplaceWithCallback(reGroupPlain, updatedLine,
                    [this](const QRegularExpressionMatch& match)
                    {
                        const QString value = StripChars(match.captured(1).trimmed(), QStringLiteral("{}"));
                        if (HasClockInfo(value))
                            return QStringLiteral("-group $%1").arg(ClockInfo(value));

                        const QString idPrefix = QStringLiteral("${%1}").arg(_IpVariables.Id);
                        if (!value.startsWith(idPrefix))
                            return QStringLiteral("-group %1%2").arg(idPrefix, value);

                        return match.captured(0);
                    });

                output.append(updatedLine);
            }

            _FlattenLines = output;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::UpdateExtractSdcAllCommand()
        // Date: 13.09.2026
        // Replaces the first argument of the remaining commands by its mapped clock
        // variable, which covers forms like "set_xxx <clock> ...". Rewritten lines are
        // re-joined with single spaces, as in the Python version.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::UpdateExtractSdcAllCommand()
        {
            static const QStringList skipUpdate = {
                QStringLiteral("create_clock"),
                QStringLiteral("create_generated_clock"),
                QStringLiteral("set_clock_groups"),
                QStringLiteral("set_case_analysis"),
                QStringLiteral("sizeof_collection"),
                QStringLiteral("set_multicycle_path"),
                QStringLiteral("set_false_path")
            };

            QStringList updatedLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty())
                {
                    updatedLines.append(line);
                    continue;
                }

                QStringList tokens = SplitOnWhitespace(stripped);
                if (tokens.isEmpty() || skipUpdate.contains(tokens.first()))
                {
                    updatedLines.append(line);
                    continue;
                }

                if (tokens.size() > 1)
                {
                    const QString clockToken = tokens.at(1).trimmed();
                    if (HasClockInfo(clockToken))
                    {
                        tokens[1] = QStringLiteral("$%1").arg(ClockInfo(clockToken));
                        updatedLines.append(tokens.join(QLatin1Char(' ')));
                        continue;
                    }
                }

                updatedLines.append(line);
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::SetFalsePath()
        // Date: 13.09.2026
        // Rewrites set_false_path. Clock endpoints are translated through _ClockIpInfo or
        // prefixed with ${IP_ID} / ${IP_HIER}, cells get the ${IP_HIER} prefix and port
        // objects become pins below ${IP_HIER}.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::SetFalsePath()
        {
            const QString& ipHier = _IpVariables.Hier;
            const QString& ipId = _IpVariables.Id;

            const auto prefixHierToClocks = [&ipHier](const QRegularExpressionMatch& match)
            {
                return QStringLiteral("[get_clocks ${%1}%2]").arg(ipHier, match.captured(1).trimmed());
            };
            const auto prefixHierToCells = [&ipHier](const QRegularExpressionMatch& match)
            {
                return QStringLiteral("[get_cells ${%1}%2]").arg(ipHier, match.captured(1).trimmed());
            };

            QStringList updatedLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    updatedLines.append(line);
                    continue;
                }

                if (!stripped.startsWith(QLatin1String("set_false_path")))
                {
                    updatedLines.append(line);
                    continue;
                }

                QString updatedLine = line;

                const QRegularExpressionMatch fromMatch = reFromClocks.match(line);
                const QRegularExpressionMatch toMatch = reToClocksCells.match(line);
                const bool hasFrom = fromMatch.hasMatch();
                const bool hasTo = toMatch.hasMatch();
                const QString fromVal = hasFrom ? fromMatch.captured(1).trimmed() : QString();
                const QString toVal = hasTo ? toMatch.captured(1).trimmed() : QString();

                // "get_clocks" already contains "get_clock", so one test covers both.
                if (line.contains(QLatin1String("get_clock")))
                {
                    if (hasFrom && HasClockInfo(fromVal))
                    {
                        const QString fromType = ClockInfo(fromVal + QStringLiteral("_type"));
                        if (fromType == QLatin1String("create_clock"))
                        {
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(fromVal),
                                QStringLiteral("[get_clocks ${%1}]").arg(ClockInfo(fromVal)));
                        }
                        else if (fromType == QLatin1String("create_generated_clock"))
                        {
                            // Python wraps the already complete expression a second time;
                            // the quirk is kept so that both tools emit the same text.
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(fromVal),
                                QStringLiteral("[get_clocks $[get_clocks ${%1}%2]]").arg(ipId, fromVal));
                        }
                    }
                    else if (hasFrom)
                    {
                        updatedLine.replace(
                            QStringLiteral("[get_clocks %1]").arg(fromVal),
                            QStringLiteral("[get_clocks ${%1}%2]").arg(ipId, fromVal));
                    }

                    if (hasTo && HasClockInfo(toVal))
                    {
                        const QString toType = ClockInfo(toVal + QStringLiteral("_type"));
                        if (toType == QLatin1String("create_clock"))
                        {
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(toVal),
                                QStringLiteral("[get_clocks ${%1}]").arg(ClockInfo(toVal)));
                        }
                        else if (toType == QLatin1String("create_generated_clock"))
                        {
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(toVal),
                                QStringLiteral("[get_clocks ${%1}%2]").arg(ipId, toVal));
                        }
                    }
                    else if (hasTo)
                    {
                        // The get_cells rewrite of this branch is commented out in Python,
                        // so only clock objects are prefixed here.
                        if (!line.contains(QLatin1String("get_cells")))
                            updatedLine = ReplaceWithCallback(reGetClocksBlock, updatedLine, prefixHierToClocks);
                    }
                    // Python's remaining "-through only" branch is fully commented out.

                    if (line.contains(QLatin1String("get_cells")))
                        updatedLine = ReplaceWithCallback(reGetCellsBlock, updatedLine, prefixHierToCells);
                }
                else
                {
                    if (line.contains(QLatin1String("get_port")))
                    {
                        updatedLine = ReplaceWithCallback(reFromToIsolated, updatedLine,
                            [](const QRegularExpressionMatch&) { return QStringLiteral("-th"); });
                    }

                    if (hasTo && !toVal.isEmpty() && !line.contains(QLatin1String("get_cells")))
                        updatedLine = ReplaceWithCallback(reGetClocksBlock, updatedLine, prefixHierToClocks);

                    if (line.contains(QLatin1String("get_cells")))
                        updatedLine = ReplaceWithCallback(reGetCellsBlock, updatedLine, prefixHierToCells);
                }

                updatedLine = ReplaceWithCallback(rePortsOrPinsBlock, updatedLine,
                    [&ipHier](const QRegularExpressionMatch& match)
                    {
                        return QStringLiteral("[get_pins ${%1}%2]").arg(ipHier, match.captured(2).trimmed());
                    });

                updatedLine = ReplaceWithCallback(reGetClocksBlock, updatedLine,
                    [this](const QRegularExpressionMatch& match)
                    {
                        const QString clockVal = match.captured(1).trimmed();
                        if (HasClockInfo(clockVal))
                            return QStringLiteral("[get_clocks $%1]").arg(ClockInfo(clockVal));
                        return match.captured(0);
                    });

                updatedLines.append(updatedLine);
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::SetMulticyclePath()
        // Date: 13.09.2026
        // Rewrites set_multicycle_path. The structure follows SetFalsePath() but the cell
        // rewrites of the -to and -through branches are active here, and -from / -to are
        // turned into -th whenever they address a port or a pin instead of a clock.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::SetMulticyclePath()
        {
            const QString& ipHier = _IpVariables.Hier;
            const QString& ipId = _IpVariables.Id;

            const auto prefixHierToClocks = [&ipHier](const QRegularExpressionMatch& match)
            {
                return QStringLiteral("[get_clocks ${%1}%2]").arg(ipHier, match.captured(1).trimmed());
            };
            const auto prefixHierToCells = [&ipHier](const QRegularExpressionMatch& match)
            {
                return QStringLiteral("[get_cells ${%1}%2]").arg(ipHier, match.captured(1).trimmed());
            };

            QStringList updatedLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    updatedLines.append(line);
                    continue;
                }

                if (!stripped.startsWith(QLatin1String("set_multicycle_path")))
                {
                    updatedLines.append(line);
                    continue;
                }

                QString updatedLine = line;

                const QRegularExpressionMatch fromMatch = reFromClocks.match(line);
                const QRegularExpressionMatch toMatch = reToClocksCells.match(line);
                const QRegularExpressionMatch throughMatch = reThroughClocksCells.match(line);
                const bool hasFrom = fromMatch.hasMatch();
                const bool hasTo = toMatch.hasMatch();
                const QString fromVal = hasFrom ? fromMatch.captured(1).trimmed() : QString();
                const QString toVal = hasTo ? toMatch.captured(1).trimmed() : QString();
                const QString throughVal = throughMatch.hasMatch() ? throughMatch.captured(1).trimmed() : QString();

                if (line.contains(QLatin1String("get_clock")))
                {
                    updatedLine = UpdateFromToThIfGetPort(line);

                    if (hasFrom && HasClockInfo(fromVal))
                    {
                        const QString fromType = ClockInfo(fromVal + QStringLiteral("_type"));
                        if (fromType == QLatin1String("create_clock"))
                        {
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(fromVal),
                                QStringLiteral("[get_clocks ${%1}]").arg(ClockInfo(fromVal)));
                        }
                        else if (fromType == QLatin1String("create_generated_clock"))
                        {
                            // Same double wrapping quirk as in SetFalsePath().
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(fromVal),
                                QStringLiteral("[get_clocks $[get_clocks ${%1}%2]]").arg(ipId, fromVal));
                        }
                    }
                    else if (hasFrom)
                    {
                        updatedLine.replace(
                            QStringLiteral("[get_clocks %1]").arg(fromVal),
                            QStringLiteral("[get_clocks ${%1}%2]").arg(ipId, fromVal));
                    }

                    if (hasTo && HasClockInfo(toVal))
                    {
                        const QString toType = ClockInfo(toVal + QStringLiteral("_type"));
                        if (toType == QLatin1String("create_clock"))
                        {
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(toVal),
                                QStringLiteral("[get_clocks ${%1}]").arg(ClockInfo(toVal)));
                        }
                        else if (toType == QLatin1String("create_generated_clock"))
                        {
                            updatedLine.replace(
                                QStringLiteral("[get_clocks %1]").arg(toVal),
                                QStringLiteral("[get_clocks ${%1}%2]").arg(ipId, toVal));
                        }
                    }
                    else if (hasTo)
                    {
                        if (line.contains(QLatin1String("get_cells")))
                            updatedLine = ReplaceWithCallback(reGetCellsBlock, updatedLine, prefixHierToCells);
                        else
                            updatedLine = ReplaceWithCallback(reGetClocksBlock, updatedLine, prefixHierToClocks);
                    }
                    else if (!throughVal.isEmpty())
                    {
                        updatedLine = ReplaceWithCallback(reGetCellsBlock, updatedLine, prefixHierToCells);
                    }
                }
                else if (line.contains(QLatin1String("-from")) && line.contains(QLatin1String("-to")))
                {
                    if (line.contains(QLatin1String("get_cells")))
                        updatedLine = ReplaceWithCallback(reGetCellsBlock, updatedLine, prefixHierToCells);
                }
                else
                {
                    updatedLine = UpdateFromToThIfGetPort(line);

                    if (hasTo && !toVal.isEmpty())
                    {
                        if (line.contains(QLatin1String("get_cells")))
                            updatedLine = ReplaceWithCallback(reGetCellsBlock, updatedLine, prefixHierToCells);
                        else
                            updatedLine = ReplaceWithCallback(reGetClocksBlock, updatedLine, prefixHierToClocks);
                    }
                }

                // Braced objects first, then the unbraced ones. Unlike SetFalsePath() the
                // Python version does not trim the captured object name here.
                updatedLine = ReplaceWithCallback(rePortsOrPinsBraced, updatedLine,
                    [&ipHier](const QRegularExpressionMatch& match)
                    {
                        return QStringLiteral("[get_pins ${%1}%2]").arg(ipHier, match.captured(2));
                    });
                updatedLine = ReplaceWithCallback(rePortsOrPinsUnbraced, updatedLine,
                    [&ipHier](const QRegularExpressionMatch& match)
                    {
                        return QStringLiteral("[get_pins ${%1}%2]").arg(ipHier, match.captured(2));
                    });

                updatedLine = ReplaceWithCallback(reGetClocksBlock, updatedLine,
                    [this](const QRegularExpressionMatch& match)
                    {
                        const QString clockVal = match.captured(1).trimmed();
                        if (HasClockInfo(clockVal))
                            return QStringLiteral("[get_clocks $%1]").arg(ClockInfo(clockVal));
                        return match.captured(0);
                    });

                updatedLine = UpdateFromToThIfGetPin(updatedLine);
                updatedLines.append(updatedLine);
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::SizeofCollection()
        // Date: 13.09.2026
        // Rewrites the collection argument of sizeof_collection into a -quiet pin query
        // below ${IP_HIER}, so that a missing object does not abort the SoC script.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::SizeofCollection()
        {
            const QString& ipHier = _IpVariables.Hier;

            QStringList updatedLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    updatedLines.append(line);
                    continue;
                }

                if (!line.contains(QLatin1String("sizeof_collection")))
                {
                    updatedLines.append(line);
                    continue;
                }

                updatedLines.append(ReplaceWithCallback(rePortsOrPinsBlock, line,
                    [&ipHier](const QRegularExpressionMatch& match)
                    {
                        QStringList tokens = SplitOnWhitespace(match.captured(2));
                        tokens.removeAll(QStringLiteral("-quiet"));
                        return QStringLiteral("[get_pins -quiet ${%1}%2]")
                            .arg(ipHier, tokens.join(QLatin1Char(' ')).trimmed());
                    }));
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::SetCaseAnalysis()
        // Date: 13.09.2026
        // Flattens the Tcl braces of set_case_analysis and turns its objects into pins
        // below ${IP_HIER}.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::SetCaseAnalysis()
        {
            const QString& ipHier = _IpVariables.Hier;

            QStringList updatedLines;
            for (const QString& line : _FlattenLines)
            {
                const QString stripped = line.trimmed();
                if (stripped.isEmpty() || stripped.startsWith(QLatin1Char('#')))
                {
                    updatedLines.append(line);
                    continue;
                }

                if (!line.contains(QLatin1String("set_case_analysis")))
                {
                    updatedLines.append(line);
                    continue;
                }

                QString updatedLine = ReplaceWithCallback(reBracedGroup, line,
                    [](const QRegularExpressionMatch& match) { return match.captured(1); });

                updatedLine = ReplaceWithCallback(rePortsOrPinsBlock, updatedLine,
                    [&ipHier](const QRegularExpressionMatch& match)
                    {
                        QStringList tokens = SplitOnWhitespace(match.captured(2));
                        tokens.removeAll(QStringLiteral("-quiet"));
                        return QStringLiteral("[get_pins ${%1}%2]")
                            .arg(ipHier, tokens.join(QLatin1Char(' ')).trimmed());
                    });

                updatedLines.append(updatedLine);
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::GetClocksRuleFinalize()
        // Date: 13.09.2026
        // Last pass over the whole file: every [get_clocks ...] that does not yet reference
        // a Tcl variable is mapped through _ClockIpInfo or prefixed with ${IP_ID}.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::GetClocksRuleFinalize()
        {
            QStringList updatedLines;
            for (const QString& originalLine : _FlattenLines)
            {
                QString line = originalLine;
                if (line.trimmed().isEmpty())
                {
                    updatedLines.append(line);
                    continue;
                }

                if (!line.contains(QLatin1String("get_clocks")))
                {
                    updatedLines.append(line);
                    continue;
                }

                // All objects are collected from the untouched line first, like the Python
                // re.findall(), and only then replaced one by one.
                QStringList clockObjects;
                for (auto it = reGetClocksBlock.globalMatch(line); it.hasNext();)
                    clockObjects.append(it.next().captured(1));

                for (const QString& clockObject : clockObjects)
                {
                    if (clockObject.contains(QLatin1Char('$')))
                        continue;

                    const QString newVal = HasClockInfo(clockObject)
                        ? QStringLiteral("$%1").arg(ClockInfo(clockObject))
                        : QStringLiteral("${%1}%2").arg(_IpVariables.Id, clockObject);

                    line.replace(
                        QStringLiteral("[get_clocks %1]").arg(clockObject),
                        QStringLiteral("[get_clocks %1]").arg(newVal));
                }

                updatedLines.append(line);
            }

            _FlattenLines = updatedLines;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::UpdateFromToThIfGetPort()
        // Date: 13.09.2026
        // Only the first -from / -to placed before the port object is turned into -th, so
        // that a port based exception becomes a through exception on the SoC net.
        //---------------------------------------------------------------------------------
        QString IpSdcGenerator::UpdateFromToThIfGetPort(const QString& line) const
        {
            const QRegularExpressionMatch matchPort = rePortObjectLoose.match(line);
            if (!matchPort.hasMatch())
                return line;

            const qsizetype portStart = matchPort.capturedStart(0);
            for (auto it = reFromTo.globalMatch(line); it.hasNext();)
            {
                const QRegularExpressionMatch flagMatch = it.next();
                if (flagMatch.capturedStart(0) >= portStart)
                    continue;

                return line.left(flagMatch.capturedStart(0))
                    + QStringLiteral("-th")
                    + line.mid(flagMatch.capturedEnd(0));
            }

            return line;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::UpdateFromToThIfGetPin()
        // Date: 13.09.2026
        // Python builds the [get_pins ...] iterator on the original line and rewrites the
        // line inside the loop, so the pin offsets stay those of the original text while
        // the flag offsets follow the already rewritten line. The two step implementation
        // below reproduces that behaviour.
        //---------------------------------------------------------------------------------
        QString IpSdcGenerator::UpdateFromToThIfGetPin(const QString& line) const
        {
            QList<qsizetype> pinPositions;
            for (auto it = rePinObjectLoose.globalMatch(line); it.hasNext();)
                pinPositions.append(it.next().capturedStart(0));

            QString result = line;
            for (const qsizetype pinPos : pinPositions)
            {
                result = ReplaceWithCallback(reFromTo, result,
                    [pinPos](const QRegularExpressionMatch& flagMatch)
                    {
                        if (flagMatch.capturedStart(0) < pinPos)
                            return QStringLiteral("-th");
                        return flagMatch.captured(0);
                    });
            }

            return result;
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::HasClockInfo()
        // Date: 13.09.2026
        // Equivalent of the Python "key in self.clock_ip_info" test (see header).
        //---------------------------------------------------------------------------------
        bool IpSdcGenerator::HasClockInfo(const QString& key) const
        {
            return _ClockIpInfo.contains(key);
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::ClockInfo()
        // Date: 13.09.2026
        // Reads a string entry of _ClockIpInfo. A decimal index key holds a nested map and
        // converts to an empty string, which keeps the caller code simple (see header).
        //---------------------------------------------------------------------------------
        QString IpSdcGenerator::ClockInfo(const QString& key) const
        {
            return _ClockIpInfo.value(key).toString();
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::RecordClockLog()
        // Date: 13.09.2026
        // Appends one clock mapping to the UI log, overwriting an existing entry in place
        // so that the insertion order of the Python dict is preserved.
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::RecordClockLog(const QString& variable, const QString& original)
        {
            for (ClockLogEntry& entry : _PrettyPrintClockIpInfo)
            {
                if (entry.Variable != variable)
                    continue;

                entry.Original = original;
                return;
            }

            _PrettyPrintClockIpInfo.append(ClockLogEntry{ variable, original });
        }

        //---------------------------------------------------------------------------------
        // Function: IpSdcGenerator::AddWarning()
        // Date: 13.09.2026
        // Records a message for a case the Python script reports through a print or turns
        // into an exception (see header).
        //---------------------------------------------------------------------------------
        void IpSdcGenerator::AddWarning(const QString& message)
        {
            _InfoLines.append(QStringLiteral("[WARN] %1").arg(message));
        }
    }
}
