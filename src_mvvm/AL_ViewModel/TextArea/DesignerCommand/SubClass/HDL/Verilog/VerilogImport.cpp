#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/Verilog/VerilogImport.h>

#include <VerilogImporter.h>

#include <KactusAPI/PortsInterface.h>
#include <KactusAPI/IPXactSystemVerilogParser.h>
#include <KactusAPI/ComponentParameterFinder.h>
#include <KactusAPI/ExpressionFormatter.h>
#include <KactusAPI/Validators/Component/PortValidator.h>

#include <IPXACTModels/common/DirectionTypes.h>

#include <QFile>
#include <QFileInfo>
#include <QTextStream>

#include <algorithm>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace HDLCommand
            {
                namespace VerilogCommand
                {
                    namespace
                    {
                        struct WirePortRow
                        {
                            QString Name;
                            QString Direction;
                            QString LeftBound;
                            QString RightBound;
                            QString Width;
                            QString Type;
                            QString DefaultValue;
                        };

                        QString FormatTable(QList<WirePortRow> const& rows)
                        {
                            const QStringList headers = {
                                QStringLiteral("Name"),
                                QStringLiteral("Direction"),
                                QStringLiteral("Left (higher) bound"),
                                QStringLiteral("Right (lower) bound"),
                                QStringLiteral("Width"),
                                QStringLiteral("Type"),
                                QStringLiteral("Default value")
                            };

                            QList<int> widths;
                            widths.reserve(headers.size());
                            for (QString const& header : headers)
                            {
                                widths.append(static_cast<int>(header.size()));
                            }

                            for (WirePortRow const& row : rows)
                            {
                                widths[0] = std::max(widths[0], static_cast<int>(row.Name.size()));
                                widths[1] = std::max(widths[1], static_cast<int>(row.Direction.size()));
                                widths[2] = std::max(widths[2], static_cast<int>(row.LeftBound.size()));
                                widths[3] = std::max(widths[3], static_cast<int>(row.RightBound.size()));
                                widths[4] = std::max(widths[4], static_cast<int>(row.Width.size()));
                                widths[5] = std::max(widths[5], static_cast<int>(row.Type.size()));
                                widths[6] = std::max(widths[6], static_cast<int>(row.DefaultValue.size()));
                            }

                            auto formatLine = [&widths](QStringList const& cells) -> QString
                            {
                                QStringList padded;
                                padded.reserve(cells.size());
                                for (int i = 0; i < cells.size(); ++i)
                                {
                                    padded.append(cells.at(i).leftJustified(widths.at(i), QLatin1Char(' ')));
                                }
                                return QStringLiteral("    ") + padded.join(QStringLiteral("  "));
                            };

                            QStringList lines;
                            lines.append(formatLine(headers));
                            for (WirePortRow const& row : rows)
                            {
                                lines.append(formatLine({
                                    row.Name,
                                    row.Direction,
                                    row.LeftBound,
                                    row.RightBound,
                                    row.Width,
                                    row.Type,
                                    row.DefaultValue
                                }));
                            }

                            return lines.join(QLatin1Char('\n'));
                        }
                    }

                    Import::Import()
                        : _TCL_Interp(nullptr)
                    {
                    }

                    Import::Import(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                        : _TCL_Interp(tcl_Interp)
                        , _ModelMain(modelMain)
                    {
                        Q_UNUSED(_TCL_Interp)
                        Q_UNUSED(_ModelMain)
                    }

                    QString Import::Help()
                    {
                // Changed: 17.09.2026 — Linux-style Usage help.

                        QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  hdl verilog import <absolutePath> [moduleName]\n"
                        "\n"
                        "  moduleName is optional; the first module in the file is used when omitted.\n"
                        "\n"
                        "Import a Verilog file and dump wire ports (same pipeline as Component Wizard).\n");

                        return helpText;
                    }

                    //-----
                    // Function: Import::Execute()
                    // Changed: 17.09.2026 — File/module via ArgParse -file= [-module=] (startIndex=3).
                    //-----
                    QPair<int, QString> Import::Execute(int argc, const char* argv[])
                    {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("file"),
                            QStringLiteral("module"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                        if (!dash.Ok)
                        {
                            return {
                                TCL_ERROR,
                                QStringLiteral("[ ERROR ] | HDL - Verilog - Import | %1").arg(dash.Error)
                            };
                        }

                        const QString filePath = dash.Values.value(QStringLiteral("file")).trimmed();
                        if (filePath.isEmpty())
                        {
                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | Argument error.\n"
                                "    : -file= is required.\n"
                                "    : Usage: hdl verilog import -file=<absolutePath> [-module=<moduleName>]") };
                        }

                        const QFileInfo fileInfo(filePath);

                        ALOGD(QStringLiteral("begin file=%1").arg(filePath));

                        if (!fileInfo.isAbsolute())
                        {
                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | Path error.\n"
                                "    : Path must be absolute: %1").arg(filePath) };
                        }

                        if (!fileInfo.exists() || !fileInfo.isFile())
                        {
                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | File error.\n"
                                "    : File not found: %1").arg(filePath) };
                        }

                        QFile file(filePath);
                        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
                        {
                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | File error.\n"
                                "    : Cannot read file: %1").arg(filePath) };
                        }

                        QTextStream stream(&file);
                        stream.setEncoding(QStringConverter::Utf8);
                        const QString fileContent = stream.readAll();
                        file.close();

                        ALOGD(QStringLiteral("fileRead bytes=%1").arg(fileContent.size()));

                        AL_Plugins::VerilogImporter importer;

                        QSharedPointer<AL_IPXACTModels::Component> targetComponent(new AL_IPXACTModels::Component());
                        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(
                            new AL_KactusAPI::ComponentParameterFinder(targetComponent));
                        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser(
                            new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

                        importer.setExpressionParser(expressionParser);

                        const QStringList moduleDeclarations = importer.getFileComponents(fileContent);
                        if (moduleDeclarations.isEmpty())
                        {
                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | Parse error.\n"
                                "    : No module declaration found in: %1").arg(filePath) };
                        }

                        QStringList availableModuleNames;
                        for (QString const& moduleDeclaration : moduleDeclarations)
                        {
                            availableModuleNames.append(importer.getComponentName(moduleDeclaration));
                        }

                        // Optional module filter from -module=. Changed: 17.09.2026
                        const QString requestedModuleName =
                            dash.Values.value(QStringLiteral("module")).trimmed();

                        QString selectedDeclaration;
                        QString selectedModuleName;

                        if (requestedModuleName.isEmpty())
                        {
                            selectedDeclaration = moduleDeclarations.first();
                            selectedModuleName = importer.getComponentName(selectedDeclaration);
                        }
                        else
                        {
                            for (int i = 0; i < moduleDeclarations.size(); ++i)
                            {
                                if (importer.getComponentName(moduleDeclarations.at(i)) == requestedModuleName)
                                {
                                    selectedDeclaration = moduleDeclarations.at(i);
                                    selectedModuleName = requestedModuleName;
                                    break;
                                }
                            }

                            if (selectedDeclaration.isEmpty())
                            {
                                return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | Module error.\n"
                                    "    : Module not found: %1\n"
                                    "    : Available modules: %2")
                                    .arg(requestedModuleName, availableModuleNames.join(QStringLiteral(", "))) };
                            }
                        }

                        importer.import(fileContent, selectedDeclaration, targetComponent);

                        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter(
                            new AL_KactusAPI::ExpressionFormatter(parameterFinder));
                        QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator(
                            new AL_KactusAPI::Validator::PortValidator(expressionParser, targetComponent->getViews()));
                        QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface(
                            new AL_KactusAPI::PortsInterface(portValidator, expressionParser, expressionFormatter));
                        portsInterface->setPorts(targetComponent);

                        QList<WirePortRow> wireRows;
                        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port>>> ports = targetComponent->getPorts();
                        if (ports)
                        {
                            for (QSharedPointer<AL_IPXACTModels::Port> const& port : *ports)
                            {
                                if (!port || !port->getWire())
                                {
                                    continue;
                                }

                                if (port->getDirection() == AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM)
                                {
                                    continue;
                                }

                                WirePortRow row;
                                row.Name = port->name();
                                row.Direction = AL_IPXACTModels::DirectionTypes::direction2Str(port->getDirection());
                                row.LeftBound = port->getLeftBound();
                                row.RightBound = port->getRightBound();
                                row.Width = QString::fromStdString(
                                    portsInterface->getWidth(port->name().toStdString()));
                                row.Type = port->getTypeName();
                                row.DefaultValue = port->getDefaultValue();
                                wireRows.append(row);
                            }
                        }

                        std::sort(wireRows.begin(), wireRows.end(),
                            [](WirePortRow const& left, WirePortRow const& right)
                            {
                                return left.Name < right.Name;
                            });

                        if (wireRows.isEmpty())
                        {
                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog - Import | Parse error.\n"
                                "    : No wire ports parsed from module %1 in: %2")
                                .arg(selectedModuleName, filePath) };
                        }

                        QString resultText = QString("[ HDL ] | Verilog - Import\n"
                            "    file   : %1\n"
                            "    module : %2\n")
                            .arg(filePath, selectedModuleName);

                        if (requestedModuleName.isEmpty())
                        {
                            const QString fileBaseName = fileInfo.completeBaseName();
                            if (!fileBaseName.isEmpty() && fileBaseName.compare(selectedModuleName, Qt::CaseInsensitive) != 0)
                            {
                                resultText += QString("    [ WARN ] Module name (%1) differs from file name (%2); first module was selected.\n")
                                    .arg(selectedModuleName, fileBaseName);
                            }
                        }

                        resultText += QLatin1Char('\n');
                        resultText += FormatTable(wireRows);
                        resultText += QStringLiteral("\n\n    portCount=%1").arg(wireRows.size());

                        return { TCL_OK, resultText };
                    }
                }
            }
        }
    }
}
