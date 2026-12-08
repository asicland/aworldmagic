#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ComponentExcelExporter.h>

#include "xlsxdocument.h"
#include "xlsxformat.h"

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace
        {
            //! Expression-column header suffix matching CompEditor ParameterizableTable. Added: 09.09.2026
            QString ExpressionSymbol()
            {
                return QStringLiteral(", ") + QChar(0x0192) + QStringLiteral("(x)");
            }

            //! Metro light header format matching CompEditor Excel export. Added: 09.09.2026
            QXlsx::Format CreateHeaderFormat()
            {
                QXlsx::Format headerFormat;
                headerFormat.setFontBold(true);
                headerFormat.setFontSize(10);
                headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
                headerFormat.setPatternBackgroundColor(QColor(240, 240, 240));
                headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                headerFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
                headerFormat.setTextWrap(true);
                headerFormat.setBorderStyle(QXlsx::Format::BorderThin);
                return headerFormat;
            }

            //! Replaces spaces with '_' and truncates to Excel's 31-char sheet limit. Added: 09.09.2026
            QString SanitizeExcelSheetName(QString const& label)
            {
                QString sheetName = label;
                sheetName.replace(QLatin1Char(' '), QLatin1Char('_'));
                if (sheetName.size() > 31)
                {
                    sheetName = sheetName.left(31);
                }
                return sheetName;
            }

            //! Select existing sheet (replace) or create/rename for write. Added: 09.09.2026
            bool EnsureExcelSheet(QXlsx::Document& xlsx, QString const& sheetName)
            {
                if (sheetName.isEmpty())
                {
                    return true;
                }

                QStringList const names = xlsx.sheetNames();
                if (names.contains(sheetName))
                {
                    if (names.size() == 1)
                    {
                        QString const tempName = sheetName + QStringLiteral("__tmp");
                        if (!xlsx.renameSheet(sheetName, tempName))
                        {
                            return false;
                        }
                        if (!xlsx.addSheet(sheetName))
                        {
                            xlsx.renameSheet(tempName, sheetName);
                            return false;
                        }
                        xlsx.deleteSheet(tempName);
                        return xlsx.selectSheet(sheetName);
                    }

                    xlsx.deleteSheet(sheetName);
                    if (!xlsx.addSheet(sheetName))
                    {
                        return false;
                    }
                    return xlsx.selectSheet(sheetName);
                }

                if (names.size() == 1 && names.first() == QStringLiteral("Sheet1"))
                {
                    if (!xlsx.renameSheet(QStringLiteral("Sheet1"), sheetName))
                    {
                        return false;
                    }
                    return xlsx.selectSheet(sheetName);
                }

                if (!xlsx.addSheet(sheetName))
                {
                    return false;
                }
                return xlsx.selectSheet(sheetName);
            }

            //! Writes header row 1 and applies row height. Added: 09.09.2026
            void WriteHeaders(QXlsx::Document& xlsx, QStringList const& headers)
            {
                QXlsx::Format const headerFormat = CreateHeaderFormat();
                for (int column = 0; column < headers.size(); ++column)
                {
                    xlsx.write(1, column + 1, headers.at(column), headerFormat);
                }
                xlsx.setRowHeight(1, 36.0);
            }

            //! Reports progress when a callback is provided. Added: 09.09.2026
            void ReportProgress(
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QString const& status)
            {
                ++done;
                if (progress)
                {
                    progress(done, total, status);
                }
            }

            //! Width from numeric left/right bounds when possible. Added: 09.09.2026
            QString ComputeWidth(QString const& left, QString const& right)
            {
                bool okLeft = false;
                bool okRight = false;
                int const leftValue = left.toInt(&okLeft);
                int const rightValue = right.toInt(&okRight);
                if (okLeft && okRight)
                {
                    return QString::number(qAbs(leftValue - rightValue) + 1);
                }
                return QString();
            }

            //! First abstraction definition VLNV string for Bus_interfaces sheet. Added: 09.09.2026
            QString FirstAbstractionReference(QSharedPointer<AL_IPXACTModels::BusInterface> bus)
            {
                if (!bus || !bus->getAbstractionTypes())
                {
                    return QString();
                }
                for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& absType : *bus->getAbstractionTypes())
                {
                    if (absType && absType->getAbstractionRef() && absType->getAbstractionRef()->isValid())
                    {
                        return absType->getAbstractionRef()->toString(QStringLiteral(":"));
                    }
                }
                return QString();
            }

            int CountExportWorkUnits(QSharedPointer<AL_IPXACTModels::Component> component)
            {
                int total = 4; // Parameters, Wire, Transactional, Bus_interfaces sheet setups

                if (component->getParameters())
                {
                    total += component->getParameters()->size();
                }

                int wireCount = 0;
                int transactionalCount = 0;
                if (component->getPorts())
                {
                    for (QSharedPointer<AL_IPXACTModels::Port> const& port : *component->getPorts())
                    {
                        if (!port)
                        {
                            continue;
                        }
                        if (port->getWire())
                        {
                            ++wireCount;
                        }
                        else if (port->getTransactional())
                        {
                            ++transactionalCount;
                        }
                    }
                }
                total += wireCount + transactionalCount;

                if (component->getBusInterfaces())
                {
                    total += component->getBusInterfaces()->size();
                    for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
                    {
                        ++total; // Port_maps_<Bus> sheet
                        if (bus)
                        {
                            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> maps = bus->getAllPortMaps();
                            if (maps)
                            {
                                total += maps->size();
                            }
                        }
                    }
                }

                ++total; // final save step
                return qMax(total, 1);
            }

            bool WriteParametersSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsWritten)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Parameters"));
                if (!EnsureExcelSheet(xlsx, sheetName))
                {
                    return false;
                }

                QStringList headers;
                headers << QStringLiteral("Name")
                    << QStringLiteral("Display\nname")
                    << QStringLiteral("Description")
                    << QStringLiteral("Type")
                    << (QStringLiteral("Value") + ExpressionSymbol())
                    << QStringLiteral("Choice")
                    << QStringLiteral("Min")
                    << QStringLiteral("Max")
                    << QStringLiteral("Resolve")
                    << (QStringLiteral("Bit vector\nleft") + ExpressionSymbol())
                    << (QStringLiteral("Bit vector\nright") + ExpressionSymbol())
                    << (QStringLiteral("Array\nleft") + ExpressionSymbol())
                    << (QStringLiteral("Array\nright") + ExpressionSymbol());
                WriteHeaders(xlsx, headers);

                ReportProgress(progress, done, total, QStringLiteral("Exporting Parameters"));

                int row = 2;
                if (component->getParameters())
                {
                    for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *component->getParameters())
                    {
                        if (!parameter)
                        {
                            continue;
                        }
                        xlsx.write(row, 1, parameter->name());
                        xlsx.write(row, 2, parameter->displayName());
                        xlsx.write(row, 3, parameter->description());
                        xlsx.write(row, 4, parameter->getType());
                        xlsx.write(row, 5, parameter->getValue());
                        xlsx.write(row, 6, parameter->getChoiceRef());
                        xlsx.write(row, 7, parameter->getMinimumValue());
                        xlsx.write(row, 8, parameter->getMaximumValue());
                        xlsx.write(row, 9, parameter->getValueResolve());
                        xlsx.write(row, 10, parameter->getVectorLeft());
                        xlsx.write(row, 11, parameter->getVectorRight());
                        xlsx.write(row, 12, parameter->getArrayLeft());
                        xlsx.write(row, 13, parameter->getArrayRight());
                        ReportProgress(progress, done, total,
                            QStringLiteral("Exporting Parameters: %1").arg(parameter->name()));
                        ++row;
                    }
                }

                sheetsWritten << sheetName;
                return true;
            }

            bool WriteWirePortsSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsWritten)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Physical_Ports_Wire"));
                if (!EnsureExcelSheet(xlsx, sheetName))
                {
                    return false;
                }

                QStringList headers;
                headers << QStringLiteral("#")
                    << QStringLiteral("Name")
                    << QStringLiteral("Direction")
                    << (QStringLiteral("Left (higher)\nbound") + ExpressionSymbol())
                    << (QStringLiteral("Right (lower)\nbound") + ExpressionSymbol())
                    << QStringLiteral("Width")
                    << QStringLiteral("Type")
                    << (QStringLiteral("Default\nvalue") + ExpressionSymbol())
                    << (QStringLiteral("Array\nleft") + ExpressionSymbol())
                    << (QStringLiteral("Array\nright") + ExpressionSymbol())
                    << QStringLiteral("Port\ntags")
                    << QStringLiteral("Ad-hoc")
                    << QStringLiteral("Description");
                WriteHeaders(xlsx, headers);
                ReportProgress(progress, done, total, QStringLiteral("Exporting Physical Ports (Wire)"));

                int row = 2;
                int rowNumber = 1;
                if (component->getPorts())
                {
                    for (QSharedPointer<AL_IPXACTModels::Port> const& port : *component->getPorts())
                    {
                        if (!port || !port->getWire())
                        {
                            continue;
                        }
                        QString const left = port->getLeftBound();
                        QString const right = port->getRightBound();
                        xlsx.write(row, 1, rowNumber);
                        xlsx.write(row, 2, port->name());
                        xlsx.write(row, 3, AL_IPXACTModels::DirectionTypes::direction2Str(port->getDirection()));
                        xlsx.write(row, 4, left);
                        xlsx.write(row, 5, right);
                        xlsx.write(row, 6, ComputeWidth(left, right));
                        xlsx.write(row, 7, port->getTypeName());
                        xlsx.write(row, 8, port->getDefaultValue());
                        xlsx.write(row, 9, port->getArrayLeft());
                        xlsx.write(row, 10, port->getArrayRight());
                        xlsx.write(row, 11, port->getPortTags());
                        xlsx.write(row, 12, port->isAdHocVisible() ? QStringLiteral("true") : QStringLiteral("false"));
                        xlsx.write(row, 13, port->description());
                        ReportProgress(progress, done, total,
                            QStringLiteral("Exporting Wire port: %1").arg(port->name()));
                        ++row;
                        ++rowNumber;
                    }
                }

                sheetsWritten << sheetName;
                return true;
            }

            bool WriteTransactionalPortsSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsWritten)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Physical_Ports_Transactional"));
                if (!EnsureExcelSheet(xlsx, sheetName))
                {
                    return false;
                }

                QStringList headers;
                headers << QStringLiteral("#")
                    << QStringLiteral("Name")
                    << (QStringLiteral("Width") + ExpressionSymbol())
                    << QStringLiteral("Initiative")
                    << QStringLiteral("Kind")
                    << QStringLiteral("Protocol")
                    << QStringLiteral("Type")
                    << (QStringLiteral("Array\nleft") + ExpressionSymbol())
                    << (QStringLiteral("Array\nright") + ExpressionSymbol())
                    << QStringLiteral("Port\ntags")
                    << (QStringLiteral("Max\nconnections") + ExpressionSymbol())
                    << (QStringLiteral("Min\nconnections") + ExpressionSymbol())
                    << QStringLiteral("Ad-hoc")
                    << QStringLiteral("Description");
                WriteHeaders(xlsx, headers);
                ReportProgress(progress, done, total, QStringLiteral("Exporting Physical Ports (Transactional)"));

                int row = 2;
                int rowNumber = 1;
                if (component->getPorts())
                {
                    for (QSharedPointer<AL_IPXACTModels::Port> const& port : *component->getPorts())
                    {
                        if (!port || !port->getTransactional())
                        {
                            continue;
                        }
                        QSharedPointer<AL_IPXACTModels::Transactional> transactional = port->getTransactional();
                        QString protocolText;
                        if (transactional->getProtocol())
                        {
                            protocolText = transactional->getProtocol()->getProtocolType();
                            if (protocolText.isEmpty())
                            {
                                protocolText = transactional->getProtocol()->getCustomProtocolType();
                            }
                        }
                        xlsx.write(row, 1, rowNumber);
                        xlsx.write(row, 2, port->name());
                        xlsx.write(row, 3, transactional->getBusWidth());
                        xlsx.write(row, 4, transactional->getInitiative());
                        xlsx.write(row, 5, transactional->getKind());
                        xlsx.write(row, 6, protocolText);
                        xlsx.write(row, 7, port->getTypeName());
                        xlsx.write(row, 8, port->getArrayLeft());
                        xlsx.write(row, 9, port->getArrayRight());
                        xlsx.write(row, 10, port->getPortTags());
                        xlsx.write(row, 11, transactional->getMaxConnections());
                        xlsx.write(row, 12, transactional->getMinConnections());
                        xlsx.write(row, 13, port->isAdHocVisible() ? QStringLiteral("true") : QStringLiteral("false"));
                        xlsx.write(row, 14, port->description());
                        ReportProgress(progress, done, total,
                            QStringLiteral("Exporting Transactional port: %1").arg(port->name()));
                        ++row;
                        ++rowNumber;
                    }
                }

                sheetsWritten << sheetName;
                return true;
            }

            // Changed: 14.09.2026 — Last column System group for system/mirroredSystem
            // (keep Description as column 5 so old 5-column workbooks still import).
            bool WriteBusInterfacesSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsWritten)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Bus_interfaces"));
                if (!EnsureExcelSheet(xlsx, sheetName))
                {
                    return false;
                }

                QStringList headers;
                headers << QStringLiteral("Name")
                    << QStringLiteral("Bus definition")
                    << QStringLiteral("Abstraction definition")
                    << QStringLiteral("Interface mode")
                    << QStringLiteral("Description")
                    << QStringLiteral("System group");
                WriteHeaders(xlsx, headers);
                ReportProgress(progress, done, total, QStringLiteral("Exporting Bus interfaces"));

                int row = 2;
                if (component->getBusInterfaces())
                {
                    for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
                    {
                        if (!bus)
                        {
                            continue;
                        }
                        xlsx.write(row, 1, bus->name());
                        xlsx.write(row, 2, bus->getBusType().toString(QStringLiteral(":")));
                        xlsx.write(row, 3, FirstAbstractionReference(bus));
                        General::InterfaceMode const mode = bus->getInterfaceMode();
                        xlsx.write(row, 4, General::interfaceMode2Str(mode));
                        xlsx.write(row, 5, bus->description());
                        QString systemGroup;
                        if (mode == General::SYSTEM || mode == General::MIRROREDSYSTEM)
                        {
                            systemGroup = bus->getSystem();
                        }
                        xlsx.write(row, 6, systemGroup);
                        ReportProgress(progress, done, total,
                            QStringLiteral("Exporting Bus interface: %1").arg(bus->name()));
                        ++row;
                    }
                }

                sheetsWritten << sheetName;
                return true;
            }

            bool WritePortMapsSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::BusInterface> bus,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsWritten)
            {
                if (!bus)
                {
                    return true;
                }

                QString const sheetName = SanitizeExcelSheetName(
                    QStringLiteral("Port_maps_%1").arg(bus->name()));
                if (!EnsureExcelSheet(xlsx, sheetName))
                {
                    return false;
                }

                QStringList headers;
                headers << QStringLiteral("Requirement")
                    << QStringLiteral("Logical Width")
                    << (QStringLiteral("Logical left") + ExpressionSymbol())
                    << (QStringLiteral("Logical right") + ExpressionSymbol())
                    << QStringLiteral("Logical signal")
                    << QStringLiteral("Physical port")
                    << QStringLiteral("Physical Width")
                    << (QStringLiteral("Physical left") + ExpressionSymbol())
                    << (QStringLiteral("Physical right") + ExpressionSymbol())
                    << QStringLiteral("Invert")
                    << QStringLiteral("Informative")
                    << (QStringLiteral("Tie Off") + ExpressionSymbol());
                WriteHeaders(xlsx, headers);
                ReportProgress(progress, done, total,
                    QStringLiteral("Exporting Port maps: %1").arg(bus->name()));

                int row = 2;
                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> maps = bus->getAllPortMaps();
                if (maps)
                {
                    for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *maps)
                    {
                        if (!portMap)
                        {
                            continue;
                        }

                        QString logicalName;
                        QString logicalLeft;
                        QString logicalRight;
                        if (portMap->getLogicalPort())
                        {
                            logicalName = portMap->getLogicalPort()->name_;
                            if (portMap->getLogicalPort()->range_)
                            {
                                logicalLeft = portMap->getLogicalPort()->range_->getLeft();
                                logicalRight = portMap->getLogicalPort()->range_->getRight();
                            }
                        }

                        QString physicalName;
                        QString physicalLeft;
                        QString physicalRight;
                        if (portMap->getPhysicalPort())
                        {
                            physicalName = portMap->getPhysicalPort()->name_;
                            if (portMap->getPhysicalPort()->partSelect_)
                            {
                                physicalLeft = portMap->getPhysicalPort()->partSelect_->getLeftRange();
                                physicalRight = portMap->getPhysicalPort()->partSelect_->getRightRange();
                            }
                        }

                        // Presence/width from abs-def are unavailable without library lookup; leave blank. Added: 09.09.2026
                        xlsx.write(row, 1, QString());
                        xlsx.write(row, 2, QString());
                        xlsx.write(row, 3, logicalLeft);
                        xlsx.write(row, 4, logicalRight);
                        xlsx.write(row, 5, logicalName);
                        xlsx.write(row, 6, physicalName);
                        xlsx.write(row, 7, ComputeWidth(physicalLeft, physicalRight));
                        xlsx.write(row, 8, physicalLeft);
                        xlsx.write(row, 9, physicalRight);
                        xlsx.write(row, 10, portMap->getInvert().toString().isEmpty()
                            ? QStringLiteral("false") : portMap->getInvert().toString());
                        xlsx.write(row, 11, portMap->getIsInformative().toString().isEmpty()
                            ? QStringLiteral("false") : portMap->getIsInformative().toString());
                        xlsx.write(row, 12, portMap->getLogicalTieOff());
                        ReportProgress(progress, done, total,
                            QStringLiteral("Exporting Port map: %1").arg(logicalName));
                        ++row;
                    }
                }

                sheetsWritten << sheetName;
                return true;
            }

            //! True when every cell is empty after trim. Added: 09.09.2026
            bool IsExcelRowEmpty(QStringList const& row)
            {
                for (QString const& cell : row)
                {
                    if (!cell.trimmed().isEmpty())
                    {
                        return false;
                    }
                }
                return true;
            }

            //! Reads one Excel data row (1-based columns). Added: 09.09.2026
            QStringList ReadExcelRow(QXlsx::Document& xlsx, int row, int columnCount)
            {
                QStringList items;
                items.reserve(columnCount);
                for (int column = 1; column <= columnCount; ++column)
                {
                    items.append(xlsx.read(row, column).toString());
                }
                return items;
            }

            //! Parses true / 1 / checked (case-insensitive). Added: 09.09.2026
            bool IsTruthyText(QString const& text)
            {
                QString const lower = text.trimmed().toLower();
                return lower == QLatin1String("true")
                    || lower == QLatin1String("1")
                    || lower == QLatin1String("checked");
            }

            //! Selects sheet if present; returns false when missing. Added: 09.09.2026
            bool SelectExistingSheet(QXlsx::Document& xlsx, QString const& sheetName)
            {
                if (!xlsx.sheetNames().contains(sheetName))
                {
                    return false;
                }
                return xlsx.selectSheet(sheetName);
            }

            //! Counts import work units from workbook dimensions. Added: 09.09.2026
            int CountImportWorkUnits(QXlsx::Document& xlsx, QStringList const& requiredSheets)
            {
                int total = requiredSheets.size() + 1; // sheet setups + clear/save marker
                for (QString const& sheetName : requiredSheets)
                {
                    if (!SelectExistingSheet(xlsx, sheetName))
                    {
                        continue;
                    }
                    int const lastRow = xlsx.dimension().lastRow();
                    if (lastRow >= 2)
                    {
                        total += lastRow - 1;
                    }
                }
                QStringList const names = xlsx.sheetNames();
                for (QString const& name : names)
                {
                    if (!name.startsWith(QStringLiteral("Port_maps_")))
                    {
                        continue;
                    }
                    ++total;
                    if (SelectExistingSheet(xlsx, name))
                    {
                        int const lastRow = xlsx.dimension().lastRow();
                        if (lastRow >= 2)
                        {
                            total += lastRow - 1;
                        }
                    }
                }
                return qMax(total, 1);
            }

            bool ImportParametersSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsImported,
                QString& errorMessage)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Parameters"));
                if (!SelectExistingSheet(xlsx, sheetName))
                {
                    errorMessage = QStringLiteral("Missing sheet \"%1\".").arg(sheetName);
                    return false;
                }
                ReportProgress(progress, done, total, QStringLiteral("Importing Parameters"));

                component->getParameters()->clear();
                int const lastRow = xlsx.dimension().lastRow();
                for (int row = 2; row <= lastRow; ++row)
                {
                    QStringList const items = ReadExcelRow(xlsx, row, 13);
                    if (IsExcelRowEmpty(items))
                    {
                        continue;
                    }
                    QSharedPointer<AL_IPXACTModels::Parameter> parameter(
                        new AL_IPXACTModels::Parameter());
                    parameter->setName(items.at(0).trimmed());
                    parameter->setDisplayName(items.at(1));
                    parameter->setDescription(items.at(2));
                    parameter->setType(items.at(3));
                    parameter->setValue(items.at(4));
                    parameter->setChoiceRef(items.at(5));
                    parameter->setMinimumValue(items.at(6));
                    parameter->setMaximumValue(items.at(7));
                    parameter->setValueResolve(items.at(8));
                    parameter->setVectorLeft(items.at(9));
                    parameter->setVectorRight(items.at(10));
                    parameter->setArrayLeft(items.at(11));
                    parameter->setArrayRight(items.at(12));
                    component->getParameters()->append(parameter);
                    ReportProgress(progress, done, total,
                        QStringLiteral("Importing Parameter: %1").arg(parameter->name()));
                }

                sheetsImported << sheetName;
                return true;
            }

            bool ImportWirePortsSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsImported,
                QString& errorMessage)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Physical_Ports_Wire"));
                if (!SelectExistingSheet(xlsx, sheetName))
                {
                    errorMessage = QStringLiteral("Missing sheet \"%1\".").arg(sheetName);
                    return false;
                }
                ReportProgress(progress, done, total, QStringLiteral("Importing Physical Ports (Wire)"));

                int const lastRow = xlsx.dimension().lastRow();
                for (int row = 2; row <= lastRow; ++row)
                {
                    QStringList const items = ReadExcelRow(xlsx, row, 13);
                    if (IsExcelRowEmpty(items))
                    {
                        continue;
                    }
                    QString const name = items.at(1).trimmed();
                    if (name.isEmpty())
                    {
                        continue;
                    }
                    QSharedPointer<AL_IPXACTModels::Port> port(new AL_IPXACTModels::Port(name));
                    QSharedPointer<AL_IPXACTModels::Wire> wire(new AL_IPXACTModels::Wire());
                    port->setWire(wire);
                    port->setDirection(AL_IPXACTModels::DirectionTypes::str2Direction(
                        items.at(2), AL_IPXACTModels::DirectionTypes::DIRECTION_INVALID));
                    port->setLeftBound(items.at(3));
                    port->setRightBound(items.at(4));
                    if (!items.at(5).trimmed().isEmpty()
                        && items.at(3).trimmed().isEmpty()
                        && items.at(4).trimmed().isEmpty())
                    {
                        bool ok = false;
                        int const width = items.at(5).toInt(&ok);
                        if (ok && width > 0)
                        {
                            port->setPortSize(width);
                        }
                    }
                    if (!items.at(6).trimmed().isEmpty())
                    {
                        port->setTypeName(items.at(6).trimmed());
                    }
                    port->setDefaultValue(items.at(7));
                    port->setArrayLeft(items.at(8));
                    port->setArrayRight(items.at(9));
                    port->setPortTags(items.at(10));
                    port->setAdHocVisible(IsTruthyText(items.at(11)));
                    port->setDescription(items.at(12));
                    component->getPorts()->append(port);
                    ReportProgress(progress, done, total,
                        QStringLiteral("Importing Wire port: %1").arg(name));
                }

                sheetsImported << sheetName;
                return true;
            }

            bool ImportTransactionalPortsSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsImported,
                QString& errorMessage)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Physical_Ports_Transactional"));
                if (!SelectExistingSheet(xlsx, sheetName))
                {
                    errorMessage = QStringLiteral("Missing sheet \"%1\".").arg(sheetName);
                    return false;
                }
                ReportProgress(progress, done, total, QStringLiteral("Importing Physical Ports (Transactional)"));

                int const lastRow = xlsx.dimension().lastRow();
                for (int row = 2; row <= lastRow; ++row)
                {
                    QStringList const items = ReadExcelRow(xlsx, row, 14);
                    if (IsExcelRowEmpty(items))
                    {
                        continue;
                    }
                    QString const name = items.at(1).trimmed();
                    if (name.isEmpty())
                    {
                        continue;
                    }
                    QSharedPointer<AL_IPXACTModels::Port> port(new AL_IPXACTModels::Port(name));
                    QSharedPointer<AL_IPXACTModels::Transactional> transactional(
                        new AL_IPXACTModels::Transactional());
                    port->setTransactional(transactional);
                    transactional->setBusWidth(items.at(2));
                    transactional->setInitiative(items.at(3));
                    transactional->setKind(items.at(4));
                    if (!items.at(5).trimmed().isEmpty())
                    {
                        QSharedPointer<AL_IPXACTModels::Protocol> protocol(
                            new AL_IPXACTModels::Protocol());
                        protocol->setProtocolType(items.at(5).trimmed());
                        transactional->setProtocol(protocol);
                    }
                    if (!items.at(6).trimmed().isEmpty())
                    {
                        port->setTypeName(items.at(6).trimmed());
                    }
                    port->setArrayLeft(items.at(7));
                    port->setArrayRight(items.at(8));
                    port->setPortTags(items.at(9));
                    transactional->setMaxConnections(items.at(10));
                    transactional->setMinConnections(items.at(11));
                    port->setAdHocVisible(IsTruthyText(items.at(12)));
                    port->setDescription(items.at(13));
                    component->getPorts()->append(port);
                    ReportProgress(progress, done, total,
                        QStringLiteral("Importing Transactional port: %1").arg(name));
                }

                sheetsImported << sheetName;
                return true;
            }

            // Changed: 14.09.2026 — Read optional column 6 System group after setInterfaceMode.
            bool ImportBusInterfacesSheet(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::Component> component,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsImported,
                QString& errorMessage)
            {
                QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Bus_interfaces"));
                if (!SelectExistingSheet(xlsx, sheetName))
                {
                    errorMessage = QStringLiteral("Missing sheet \"%1\".").arg(sheetName);
                    return false;
                }
                ReportProgress(progress, done, total, QStringLiteral("Importing Bus interfaces"));

                component->getBusInterfaces()->clear();
                int const lastRow = xlsx.dimension().lastRow();
                for (int row = 2; row <= lastRow; ++row)
                {
                    QStringList const items = ReadExcelRow(xlsx, row, 6);
                    if (IsExcelRowEmpty(items))
                    {
                        continue;
                    }
                    QString const name = items.at(0).trimmed();
                    if (name.isEmpty())
                    {
                        continue;
                    }
                    QSharedPointer<AL_IPXACTModels::BusInterface> bus(
                        new AL_IPXACTModels::BusInterface());
                    bus->setName(name);
                    bus->setBusType(AL_IPXACTModels::ConfigurableVLNVReference(
                        VLNV(VLNV::BUSDEFINITION, items.at(1), QStringLiteral(":"))));
                    if (!items.at(2).trimmed().isEmpty())
                    {
                        QSharedPointer<AL_IPXACTModels::AbstractionType> absType(
                            new AL_IPXACTModels::AbstractionType());
                        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> absRef(
                            new AL_IPXACTModels::ConfigurableVLNVReference(
                                VLNV(VLNV::ABSTRACTIONDEFINITION, items.at(2), QStringLiteral(":"))));
                        absType->setAbstractionRef(absRef);
                        absType->getPortMaps()->clear();
                        bus->getAbstractionTypes()->append(absType);
                    }
                    bus->setInterfaceMode(General::str2Interfacemode(
                        items.at(3), General::INTERFACE_MODE_COUNT));
                    bus->setDescription(items.at(4));
                    // Changed: 14.09.2026 — Restore system group from column 6 after
                    // setInterfaceMode (which otherwise stamps "default").
                    General::InterfaceMode const mode = bus->getInterfaceMode();
                    if (mode == General::SYSTEM || mode == General::MIRROREDSYSTEM)
                    {
                        QString const systemGroup = items.at(5).trimmed();
                        if (!systemGroup.isEmpty())
                        {
                            bus->setSystem(systemGroup);
                        }
                    }
                    component->getBusInterfaces()->append(bus);
                    ReportProgress(progress, done, total,
                        QStringLiteral("Importing Bus interface: %1").arg(name));
                }

                sheetsImported << sheetName;
                return true;
            }

            bool ImportPortMapsForBus(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::BusInterface> bus,
                std::function<void(int, int, QString const&)> const& progress,
                int& done,
                int total,
                QStringList& sheetsImported)
            {
                if (!bus)
                {
                    return true;
                }
                QString const sheetName = SanitizeExcelSheetName(
                    QStringLiteral("Port_maps_%1").arg(bus->name()));
                if (!SelectExistingSheet(xlsx, sheetName))
                {
                    ReportProgress(progress, done, total,
                        QStringLiteral("No Port maps sheet for %1").arg(bus->name()));
                    return true;
                }
                ReportProgress(progress, done, total,
                    QStringLiteral("Importing Port maps: %1").arg(bus->name()));

                if (!bus->getAbstractionTypes() || bus->getAbstractionTypes()->isEmpty())
                {
                    QSharedPointer<AL_IPXACTModels::AbstractionType> absType(
                        new AL_IPXACTModels::AbstractionType());
                    bus->getAbstractionTypes()->append(absType);
                }
                QSharedPointer<AL_IPXACTModels::AbstractionType> absType =
                    bus->getAbstractionTypes()->first();
                absType->getPortMaps()->clear();

                int const lastRow = xlsx.dimension().lastRow();
                for (int row = 2; row <= lastRow; ++row)
                {
                    QStringList const items = ReadExcelRow(xlsx, row, 12);
                    if (IsExcelRowEmpty(items))
                    {
                        continue;
                    }
                    QSharedPointer<AL_IPXACTModels::PortMap> portMap(
                        new AL_IPXACTModels::PortMap());
                    QString const logicalName = items.at(4).trimmed();
                    QString const physicalName = items.at(5).trimmed();
                    if (!logicalName.isEmpty())
                    {
                        QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logical(
                            new AL_IPXACTModels::PortMap::LogicalPort(logicalName));
                        if (!items.at(2).trimmed().isEmpty() || !items.at(3).trimmed().isEmpty())
                        {
                            logical->range_ = QSharedPointer<AL_IPXACTModels::Range>(
                                new AL_IPXACTModels::Range(items.at(2), items.at(3)));
                        }
                        portMap->setLogicalPort(logical);
                    }
                    if (!physicalName.isEmpty())
                    {
                        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physical(
                            new AL_IPXACTModels::PortMap::PhysicalPort(physicalName));
                        if (!items.at(7).trimmed().isEmpty() || !items.at(8).trimmed().isEmpty())
                        {
                            physical->partSelect_ = QSharedPointer<AL_IPXACTModels::PartSelect>(
                                new AL_IPXACTModels::PartSelect(items.at(7), items.at(8)));
                        }
                        portMap->setPhysicalPort(physical);
                    }
                    if (!items.at(9).trimmed().isEmpty())
                    {
                        portMap->setInvert(IsTruthyText(items.at(9)));
                    }
                    if (!items.at(10).trimmed().isEmpty())
                    {
                        portMap->setIsInformative(IsTruthyText(items.at(10)));
                    }
                    portMap->setLogicalTieOff(items.at(11));
                    absType->getPortMaps()->append(portMap);
                    ReportProgress(progress, done, total,
                        QStringLiteral("Importing Port map: %1").arg(logicalName));
                }

                sheetsImported << sheetName;
                return true;
            }
        }

        //-----
        // Function: ComponentExcelExporter::Export()
        // Date: 09.09.2026
        // Writes CompEditor sheet set into outputPath with merge/replace per sheet.
        //-----
        AL_Interface::ComponentExcelExportResult ComponentExcelExporter::Export(
            QSharedPointer<AL_IPXACTModels::Component> component,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::ComponentExcelExportResult result;
            result.outputPath = outputPath;

            if (!component)
            {
                result.errorMessage = QStringLiteral("Component is null.");
                return result;
            }
            if (outputPath.isEmpty())
            {
                result.errorMessage = QStringLiteral("Output path is empty.");
                return result;
            }

            int const total = CountExportWorkUnits(component);
            int done = 0;

            QXlsx::Document xlsx(outputPath);
            if (QFile::exists(outputPath))
            {
                if (!xlsx.load())
                {
                    result.errorMessage = QStringLiteral("Could not open file %1 for writing.").arg(outputPath);
                    return result;
                }
            }

            if (!WriteParametersSheet(xlsx, component, progress, done, total, result.sheetNamesWritten)
                || !WriteWirePortsSheet(xlsx, component, progress, done, total, result.sheetNamesWritten)
                || !WriteTransactionalPortsSheet(xlsx, component, progress, done, total, result.sheetNamesWritten)
                || !WriteBusInterfacesSheet(xlsx, component, progress, done, total, result.sheetNamesWritten))
            {
                result.errorMessage = QStringLiteral("Failed to create or select an Excel sheet.");
                return result;
            }

            if (component->getBusInterfaces())
            {
                for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
                {
                    if (!WritePortMapsSheet(xlsx, bus, progress, done, total, result.sheetNamesWritten))
                    {
                        result.errorMessage = QStringLiteral("Failed to create Port maps sheet.");
                        return result;
                    }
                }
            }

            if (!xlsx.saveAs(outputPath))
            {
                result.errorMessage = QStringLiteral("Could not save file %1.").arg(outputPath);
                return result;
            }

            ReportProgress(progress, done, total, QStringLiteral("Export completed"));
            result.success = true;
            return result;
        }

        //-----
        // Function: ComponentExcelExporter::Import()
        // Date: 09.09.2026
        // Clear-and-replace CompEditor sheet set from inputPath (does not save library).
        //-----
        AL_Interface::ComponentExcelImportResult ComponentExcelExporter::Import(
            QSharedPointer<AL_IPXACTModels::Component> component,
            QString const& inputPath,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::ComponentExcelImportResult result;
            result.outputPath = inputPath;

            if (!component)
            {
                result.errorMessage = QStringLiteral("Component is null.");
                return result;
            }
            if (inputPath.isEmpty() || !QFile::exists(inputPath))
            {
                result.errorMessage = QStringLiteral("Import file not found: %1").arg(inputPath);
                return result;
            }

            QXlsx::Document xlsx(inputPath);
            if (!xlsx.load())
            {
                result.errorMessage = QStringLiteral("Could not open file %1 for reading.").arg(inputPath);
                return result;
            }

            QStringList const requiredSheets{
                SanitizeExcelSheetName(QStringLiteral("Parameters")),
                SanitizeExcelSheetName(QStringLiteral("Physical_Ports_Wire")),
                SanitizeExcelSheetName(QStringLiteral("Physical_Ports_Transactional")),
                SanitizeExcelSheetName(QStringLiteral("Bus_interfaces"))
            };

            int const total = CountImportWorkUnits(xlsx, requiredSheets);
            int done = 0;
            QString errorMessage;

            // Clear ports once before wire + transactional sheets. Added: 09.09.2026
            component->getPorts()->clear();
            ReportProgress(progress, done, total, QStringLiteral("Cleared existing ports"));

            if (!ImportParametersSheet(xlsx, component, progress, done, total, result.sheetNamesWritten, errorMessage)
                || !ImportWirePortsSheet(xlsx, component, progress, done, total, result.sheetNamesWritten, errorMessage)
                || !ImportTransactionalPortsSheet(xlsx, component, progress, done, total, result.sheetNamesWritten, errorMessage)
                || !ImportBusInterfacesSheet(xlsx, component, progress, done, total, result.sheetNamesWritten, errorMessage))
            {
                result.errorMessage = errorMessage;
                return result;
            }

            if (component->getBusInterfaces())
            {
                for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
                {
                    ImportPortMapsForBus(xlsx, bus, progress, done, total, result.sheetNamesWritten);
                }
            }

            ReportProgress(progress, done, total, QStringLiteral("Import completed"));
            result.success = true;
            return result;
        }

        //-----
        // Function: ComponentExcelExporter::ImportPortMapsSheetForBus()
        // Date: 10.09.2026
        // CompEditor Bus IF Excel import and G-Lib Import All Data share this entry.
        //-----
        bool ComponentExcelExporter::ImportPortMapsSheetForBus(
            QXlsx::Document& xlsx,
            QSharedPointer<AL_IPXACTModels::BusInterface> bus,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            int done = 0;
            int const total = 1;
            QStringList sheetsImported;
            return ImportPortMapsForBus(xlsx, bus, progress, done, total, sheetsImported);
        }
    }
}
