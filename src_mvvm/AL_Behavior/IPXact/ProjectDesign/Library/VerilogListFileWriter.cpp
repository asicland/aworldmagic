#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/VerilogListFileWriter.h>


namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            namespace Library
            {
                namespace
                {
                    const QString kAwmSynthesisDefine = QStringLiteral("+awm_synthesis_define+");
                    const QString kAwmSimulationOnly = QStringLiteral("+awm_simulation_only+");
                    const QString kAwmSynthesisOnly = QStringLiteral("+awm_synthesis_only+");

                    bool IsTrimmedLineVerilogMinusVFlag(const QString& trimmed)
                    {
                        return trimmed.size() >= 2
                            && trimmed.startsWith(QLatin1String("-v"), Qt::CaseInsensitive)
                            && (trimmed.size() == 2 || trimmed.at(2).isSpace());
                    }

                    void AppendUniqueDefine(QStringList* defineOrder, const QString& macro)
                    {
                        if (defineOrder == nullptr || macro.isEmpty() || defineOrder->contains(macro))
                            return;
                        defineOrder->append(macro);
                    }

                    void ProcessOtherLine(
                        const QString& trimmed,
                        EVerilogListGenerationMode mode,
                        QStringList* defineOrder,
                        QStringList* fileLines)
                    {
                        if (defineOrder == nullptr || fileLines == nullptr)
                            return;

                        bool hasAwmSimulationOnly = false;
                        bool hasAwmSynthesisOnly = false;
                        QStringList synthesisDefines;
                        QStringList simulationDefines;
                        QStringList remainderTokens;

                        const QStringList tokens =
                            trimmed.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);

                        for (const QString& token : tokens)
                        {
                            if (token.startsWith(kAwmSynthesisDefine, Qt::CaseInsensitive))
                            {
                                const QString macro = token.mid(kAwmSynthesisDefine.size());
                                if (!macro.isEmpty())
                                    synthesisDefines.append(macro);
                            }
                            else if (token.startsWith(kAwmSimulationOnly, Qt::CaseInsensitive))
                            {
                                hasAwmSimulationOnly = true;
                                const QString rest = token.mid(kAwmSimulationOnly.size());
                                if (!rest.isEmpty())
                                    remainderTokens.append(rest);
                            }
                            else if (token.startsWith(kAwmSynthesisOnly, Qt::CaseInsensitive))
                            {
                                hasAwmSynthesisOnly = true;
                                const QString rest = token.mid(kAwmSynthesisOnly.size());
                                if (!rest.isEmpty())
                                    remainderTokens.append(rest);
                            }
                            else if (token.startsWith(QLatin1String("+define+"), Qt::CaseInsensitive))
                            {
                                const QString macro = token.mid(8);
                                if (!macro.isEmpty())
                                    simulationDefines.append(macro);
                            }
                            else
                            {
                                remainderTokens.append(token);
                            }
                        }

                        const QString remainder = remainderTokens.join(QLatin1Char(' '));

                        if (mode == EVerilogListGenerationMode::Simulation)
                        {
                            if (hasAwmSynthesisOnly)
                                return;

                            for (const QString& macro : simulationDefines)
                                AppendUniqueDefine(defineOrder, macro);

                            if (!remainder.isEmpty())
                                fileLines->append(remainder);
                        }
                        else
                        {
                            if (hasAwmSimulationOnly)
                                return;

                            for (const QString& macro : synthesisDefines)
                                AppendUniqueDefine(defineOrder, macro);

                            if (!remainder.isEmpty())
                                fileLines->append(remainder);
                        }
                    }

                    // Added: 05.06.2026 — Replace remote DK prefix with local Get_*_PathName() for flist output.
                    QString RewriteSocDkPathPrefix(const QString& path)
                    {
                        const AwmConst* awmConst = AwmConst::Inst();
                        if (awmConst == nullptr) {
                            return path;
                        }

                        const QString& remoteTsmcDk = awmConst->Get_RemoteServer_TSMC_DK_PathName();
                        if (path.startsWith(remoteTsmcDk)) {
                            return awmConst->Get_TSMC_DK_PathName() + path.mid(remoteTsmcDk.size());
                        }

                        const QString& remoteAlDk = awmConst->Get_RemoteServer_AL_DK_PathName();
                        if (path.startsWith(remoteAlDk)) {
                            return awmConst->Get_AL_DK_PathName() + path.mid(remoteAlDk.size());
                        }

                        return path;
                    }

                    // Added: 05.06.2026 — Apply DK prefix rewrite inside +incdir+, -v, or bare path lines.
                    QString RewriteFlistOutputLine(const QString& line)
                    {
                        const QString trimmed = line.trimmed();
                        if (trimmed.startsWith(QLatin1String("+incdir+"), Qt::CaseInsensitive)) {
                            return QStringLiteral("+incdir+")
                                + RewriteSocDkPathPrefix(trimmed.mid(8));
                        }

                        if (IsTrimmedLineVerilogMinusVFlag(trimmed)) {
                            int index = 2;
                            while (index < trimmed.size() && trimmed.at(index).isSpace()) {
                                ++index;
                            }
                            const QString pathPart = trimmed.mid(index).trimmed();
                            if (pathPart.isEmpty()) {
                                return QStringLiteral("-v");
                            }
                            return QStringLiteral("-v ") + RewriteSocDkPathPrefix(pathPart);
                        }

                        return RewriteSocDkPathPrefix(trimmed);
                    }

                    /*!
                     *  Write one flist path line if not already emitted.
                     *  Added: 05.06.2026
                     *
                     *  IP-XACT traversal (DesignR / ComponentR / BehaviorComponent) can
                     *  collect the same Verilog absolute path from multiple components,
                     *  fileSets, or hierarchy levels. After remote-to-local DK prefix
                     *  rewrite, distinct inputs may also collapse to an identical output
                     *  line. Duplicate paths in system_rtl.f confuse sim/syn file lists
                     *  and inflate compile/elaborate time.
                     *
                     *  Deduplication key is the final line text (post RewriteFlistOutputLine),
                     *  compared with exact QString match in first-seen order.
                     *
                     *      @param [in,out] ts            Open output stream for the .f file.
                     *      @param [in] rawLine           Source line from vLines/incdirLines/fileLines.
                     *      @param [in,out] writtenLines  Set of lines already written in this section.
                     *      @return true if the line was written; false if skipped (empty or duplicate).
                     */
                    bool WriteUniqueFlistPathLine(
                        QTextStream& ts,
                        const QString& rawLine,
                        QSet<QString>* writtenLines)
                    {
                        if (writtenLines == nullptr) {
                            return false;
                        }

                        const QString outputLine = RewriteFlistOutputLine(rawLine);
                        if (outputLine.isEmpty()) {
                            return false;
                        }

                        if (writtenLines->contains(outputLine)) {
                            return false;
                        }

                        writtenLines->insert(outputLine);
                        ts << outputLine << QLatin1Char('\n');
                        return true;
                    }
                }

                bool WriteVerilogListFile(
                    const QStringList& fileList,
                    const QString& outPathFileName,
                    EVerilogListGenerationMode mode)
                {
                    QFileInfo fi(outPathFileName);
                    QDir().mkpath(fi.absolutePath());

                    QFile outFile(outPathFileName);
                    if (!outFile.open(QIODevice::WriteOnly))
                        return false;

                    QStringList defineOrder;
                    QStringList vLines;
                    QStringList incdirLines;
                    QStringList fileLines;

                    for (const QString& p : fileList)
                    {
                        const QString t = p.trimmed();
                        if (t.isEmpty())
                            continue;

                        if (IsTrimmedLineVerilogMinusVFlag(t))
                        {
                            vLines.append(p);
                        }
                        else if (t.startsWith(QLatin1String("+incdir+"), Qt::CaseInsensitive))
                        {
                            incdirLines.append(p);
                        }
                        else
                        {
                            ProcessOtherLine(t, mode, &defineOrder, &fileLines);
                        }
                    }

                    QTextStream ts(&outFile);
                    for (const QString& macro : defineOrder)
                        ts << QStringLiteral("+define+") << macro << QLatin1Char('\n');
                    // Changed: 05.06.2026 — Rewrite remote DK paths to local paths on write.
                    for (const QString& p : vLines)
                        ts << RewriteFlistOutputLine(p) << QLatin1Char('\n');
                    for (const QString& p : incdirLines)
                        ts << RewriteFlistOutputLine(p) << QLatin1Char('\n');

                    // Added: 05.06.2026 — Skip duplicate bare file path lines in fileLines.
                    // Only fileLines hold plain Verilog/source paths; vLines and incdirLines
                    // are emitted above without cross-section dedup (tool-specific flags differ).
                    QSet<QString> writtenFilePathLines;
                    for (const QString& p : fileLines) {
                        WriteUniqueFlistPathLine(ts, p, &writtenFilePathLines);
                    }

                    outFile.close();
                    return true;
                }
            }
        }
    }
}
