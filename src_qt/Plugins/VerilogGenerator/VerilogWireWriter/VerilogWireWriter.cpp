#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VerilogWireWriter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 21.08.2014
//
// Description:
// Class for writing a Verilog wire declaration.
//-----------------------------------------------------------------------------

#include "VerilogWireWriter.h"

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: VerilogWireWriter::VerilogWireWriter()
//-----------------------------------------------------------------------------
VerilogWireWriter::VerilogWireWriter(QString name, QPair<QString, QString> bounds, QPair<QString, QString> array)
    : name_(name), bounds_(bounds), array_(array)
{

}

//-----------------------------------------------------------------------------
// Function: VerilogWireWriter::~InterconnectionVerilogWriter()
//-----------------------------------------------------------------------------
VerilogWireWriter::~VerilogWireWriter()
{

}

//-----------------------------------------------------------------------------
// Function: VerilogWireWriter::write()
//-----------------------------------------------------------------------------
void VerilogWireWriter::write(QTextStream& output) const
{
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    output << "    " << createDeclaration() << Qt::endl;
#else
    output << "    " << createDeclaration() << endl;
#endif	
}

//-----------------------------------------------------------------------------
// Function: VerilogWireWriter::createDeclaration()
//-----------------------------------------------------------------------------
QString VerilogWireWriter::createDeclaration() const
{
    // Changed: 28.11.2026 — An IP-XACT array is an unpacked dimension after the name.
    // Putting it before the vector made wire [2:0][31:0], which is not the RTL port
    // input [31:0] name [2:0]. A port with only a vector stays wire [31:0] name.
    QString const array = formattedSize(array_);
    if (array.isEmpty())
    {
        QString declaration(QStringLiteral("wire <size> <name>;"));
        declaration.replace(QStringLiteral("<size>"), formattedSize(bounds_).leftJustified(5));
        declaration.replace(QStringLiteral("<name>"), name_);
        return declaration;
    }

    QString const vector = formattedSize(bounds_);
    QString declaration(QStringLiteral("wire <size><name> <array>;"));
    declaration.replace(QStringLiteral("<size>"), vector.isEmpty() ? QString() : vector + QLatin1Char(' '));
    declaration.replace(QStringLiteral("<name>"), name_);
    declaration.replace(QStringLiteral("<array>"), array);
    return declaration;
}

//-----------------------------------------------------------------------------
// Function: VerilogWireWriter::formattedSize()
//-----------------------------------------------------------------------------
QString VerilogWireWriter::formattedSize(QPair<QString, QString> const& bounds) const
{
	QString sizeString;

	if (bounds.first != bounds.second)
	{
		sizeString = "[" + bounds.first + ":" + bounds.second + "]";
	}

    return sizeString;
}

} // namespace AL_Plugins
