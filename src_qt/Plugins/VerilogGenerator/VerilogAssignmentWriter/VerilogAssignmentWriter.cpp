#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VerilogAssignmentWriter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 21.01.2017
//
// Description:
// Class for writing a Verilog assignments.
//-----------------------------------------------------------------------------

#include "VerilogAssignmentWriter.h"

#include <Plugins/VerilogImport/VerilogSyntax.h>

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: VerilogAssignmentWriter::VerilogAssignmentWriter()
//-----------------------------------------------------------------------------
VerilogAssignmentWriter::VerilogAssignmentWriter(QString portWireName,
    QSharedPointer<MetaPortAssignment> portAssignment,
    QSharedPointer<MetaPort> mPort,
    bool isHierPort) :
    portWireName_(portWireName),
    portAssignment_(portAssignment),
    mPort_(mPort),
    isHierarchicalPort_(isHierPort)
{
}

//-----------------------------------------------------------------------------
// Function: VerilogAssignmentWriter::write()
//-----------------------------------------------------------------------------
void VerilogAssignmentWriter::write(QTextStream& output) const
{
    QString outputLine = assignmentForPort();

    if (outputLine.isEmpty())
    {
        return;
    }

    // Suppress trivial self-assignments such as `assign foo = foo;` (or `foo = ~foo`'s
    // identity twin, which still resolves to the same net pair). These arise when an
    // ad-hoc connection's net name matches the top-level port name and produce
    // redundant / illegal Verilog after the wire declaration was already skipped.
    const int eqIdx = outputLine.indexOf(QLatin1Char('='));
    if (eqIdx > 0)
    {
        QString lhs = outputLine.left(eqIdx).trimmed();
        QString rhs = outputLine.mid(eqIdx + 1).trimmed();
        if (rhs.startsWith(QLatin1Char('~')))
        {
            // A self-inversion is intentional, keep it.
        }
        else if (!lhs.isEmpty() && lhs == rhs)
        {
            return;
        }
    }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))	
    output << QStringLiteral("    assign ") << outputLine << QStringLiteral(";") << Qt::endl;
#else
    output << QStringLiteral("    assign ") << outputLine << QStringLiteral(";") << endl;
#endif		
}

//-----------------------------------------------------------------------------
// Function: VerilogAssignmentWriter::assignmentForPort()
//-----------------------------------------------------------------------------
QString VerilogAssignmentWriter::assignmentForPort() const
{
    AL_IPXACTModels::DirectionTypes::Direction direction = mPort_->port_->getDirection();
    bool isOutPort = (direction == AL_IPXACTModels::DirectionTypes::OUT || direction == AL_IPXACTModels::DirectionTypes::INOUT);
    bool isInPort = (direction == AL_IPXACTModels::DirectionTypes::IN || direction == AL_IPXACTModels::DirectionTypes::INOUT);

    bool assignToPort = (!isHierarchicalPort_ && isInPort) || (isHierarchicalPort_ && isOutPort);
    bool assignToWire = (isHierarchicalPort_ && isInPort) || (!isHierarchicalPort_ && isOutPort);
    
    QString logicalAssign = createLogicalAssignment(assignToPort);
    QString physicalAssign = createPhysicalAssignment();

    if (logicalAssign.isEmpty() || physicalAssign.isEmpty())
    {
        return QString();
    }

    QString invert = QString();
    if (portAssignment_->invert_ && !isHierarchicalPort_)
    {
        invert = QStringLiteral("~");
    }

    if (assignToPort)
    {
        return physicalAssign +  QStringLiteral(" = ") + invert + logicalAssign;
    }
    else if (assignToWire)
    {
        return logicalAssign + QStringLiteral(" = ") + invert + physicalAssign;
    }
    else
    {
        return QString();
    }
}

//-----------------------------------------------------------------------------
// Function: VerilogAssignmentWriter::createLogicalAssignment()
// Changed: 28.11.2026 — Rewrite a whole 0x tie-off or port default on the assign
// right-hand side to <width>'h. A parsed "0x" remnant uses the original port text.
//-----------------------------------------------------------------------------
QString VerilogAssignmentWriter::createLogicalAssignment(bool assignToPort) const
{
    if (portAssignment_->wire_)
    {
        QString logicalAssign = QStringLiteral("<logicalWireName>[<logicalLeft>:<logicalRight>]");

        // The bounds of the selected part wire that will be assigned to selected bounds of the component port.
        QPair<QString, QString> logicalBounds = portAssignment_->logicalBounds_;

        // The bounds of the wire that will be assigned to selected bounds of the component port.
        QPair<QString, QString> wireBounds = portAssignment_->wire_->bounds_;
        if (logicalBounds == wireBounds)
        {
            logicalAssign.remove(QStringLiteral("[<logicalLeft>:<logicalRight>]"));
        }
        else if (logicalBounds.first == logicalBounds.second)
        {
            if (wireBounds.first == wireBounds.second)
            {
                logicalAssign.remove(QStringLiteral("[<logicalLeft>:<logicalRight>]"));
            }
            else  // If the chosen port bounds differ, must select the bit.
            {
                logicalAssign.replace(QStringLiteral("<logicalLeft>:<logicalRight>"), logicalBounds.first);
            }
        }
        else
        {
            logicalAssign.replace(QStringLiteral("<logicalLeft>"), logicalBounds.first);
            logicalAssign.replace(QStringLiteral("<logicalRight>"), logicalBounds.second);
        }

        QString portName = VerilogSyntax::legalizeName(portAssignment_->wire_->name_);
        logicalAssign.replace(QStringLiteral("<logicalWireName>"), portName);
        return logicalAssign;
    }
    else if (assignToPort)
    {    
        // If a default value is assigned to a physical port, it shall be used.
        QString defaultValue = portAssignment_->defaultValue_;
        if (defaultValue.isEmpty())
        {
            defaultValue = mPort_->defaultValue_;
        }

        // Changed: 28.11.2026 — Prefer the assignment slice width, then the port width.
        // An empty string or the parsed "0x" remnant is not a C hex literal, so the
        // original port default is tried when the stored text does not convert.
        int bitWidth = VerilogSyntax::BitWidthFromBounds(
            portAssignment_->physicalBounds_.first, portAssignment_->physicalBounds_.second);
        if (bitWidth <= 0)
        {
            bitWidth = VerilogSyntax::BitWidthFromBounds(
                mPort_->vectorBounds_.first, mPort_->vectorBounds_.second);
        }

        QString formattedHex = VerilogSyntax::FormatCStyleHexLiteral(defaultValue, bitWidth);
        if (formattedHex == defaultValue && mPort_->port_ &&
            (defaultValue.isEmpty() || defaultValue.compare(QLatin1String("0x"), Qt::CaseInsensitive) == 0))
        {
            const QString originalDefault = mPort_->port_->getDefaultValue();
            formattedHex = VerilogSyntax::FormatCStyleHexLiteral(originalDefault, bitWidth);
        }

        return formattedHex;
    }
    else
    {
        return QString();
    }
}

//-----------------------------------------------------------------------------
// Function: VerilogAssignmentWriter::createPhysicalAssignment()
//-----------------------------------------------------------------------------
QString VerilogAssignmentWriter::createPhysicalAssignment() const
{
    // Changed: 28.11.2026 — Select the unpacked array element before any vector slice.
    // name[0][31:0] matches input [31:0] name [N]. No index keeps the whole port.
    QString const indexedName = portWireName_ + portAssignment_->arrayIndex_;
    QString portAssign = indexedName + QStringLiteral("[<physicalLeft>:<physicalRight>]");

    QPair<QString, QString> portBounds = portAssignment_->physicalBounds_;
    QPair<QString, QString> logicalBounds = portAssignment_->logicalBounds_;
    if (logicalBounds == portBounds && logicalBounds == mPort_->vectorBounds_)
    {
        portAssign.remove(QStringLiteral("[<physicalLeft>:<physicalRight>]"));
    }
    // Use bounds only if they are not the same.
    else if (portBounds.first == portBounds.second)
    {
        if (mPort_->vectorBounds_.first == mPort_->vectorBounds_.second)
        {
            portAssign.remove(QStringLiteral("[<physicalLeft>:<physicalRight>]"));
        }
        else // If the chosen wire bounds differ, must select the bit.
        {
            portAssign.replace(QStringLiteral("<physicalLeft>:<physicalRight>"), portBounds.first);
        }
    }
    else
    {
        portAssign.replace(QStringLiteral("<physicalLeft>"), portBounds.first);
        portAssign.replace(QStringLiteral("<physicalRight>"), portBounds.second);
    }

    return portAssign;
}

} // namespace AL_Plugins
