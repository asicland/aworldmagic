#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VerilogTopDefaultWriter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 24.01.2017
//
// Description:
// Class for writing default values for ports of the top component.
//-----------------------------------------------------------------------------

#include "VerilogTopDefaultWriter.h"

#include <Plugins/VerilogImport/VerilogSyntax.h>

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: VerilogTopDefaultWriter::VerilogTopDefaultWriter()
//-----------------------------------------------------------------------------
VerilogTopDefaultWriter::VerilogTopDefaultWriter(QSharedPointer<MetaPort> mPort) : mPort_(mPort)
{
}

//-----------------------------------------------------------------------------
// Function: VerilogTopDefaultWriter::~VerilogTopDefaultWriter()
//-----------------------------------------------------------------------------
VerilogTopDefaultWriter::~VerilogTopDefaultWriter()
{
}

//-----------------------------------------------------------------------------
// Function: VerilogTopDefaultWriter::write()
// Changed: 28.11.2026 — A C-style 0x port default is written as <width>'h.
// The parsed default collapses 0xFF to "0x", so the original port text is used.
//-----------------------------------------------------------------------------
void VerilogTopDefaultWriter::write(QTextStream& output) const
{
    if (mPort_->port_->getDirection() != AL_IPXACTModels::DirectionTypes::OUT && mPort_->port_->getDirection() != AL_IPXACTModels::DirectionTypes::INOUT)
    {
        return;
    }

    if (mPort_->defaultValue_.isEmpty())
    {
        return;
    }

    // Changed: 28.11.2026 — Keep the parsed default unless the original port text is 0x.
    QString emittedValue = mPort_->defaultValue_;
    const int bitWidth = VerilogSyntax::BitWidthFromBounds(
        mPort_->vectorBounds_.first, mPort_->vectorBounds_.second);
    const QString originalDefault = mPort_->port_->getDefaultValue();
    const QString formattedHex = VerilogSyntax::FormatCStyleHexLiteral(originalDefault, bitWidth);
    if (formattedHex != originalDefault)
    {
        emittedValue = formattedHex;
    }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    output << "    assign " << mPort_->port_->name() << " = " << emittedValue << ";" << Qt::endl;
#else	
    output << "    assign " << mPort_->port_->name() << " = " << emittedValue << ";" << endl;    //. not surported Qt.5.14 부터 지원
#endif	

}

} // namespace AL_Plugins
