#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentVerilogWriter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 01.08.2014
//
// Description:
// Class for writing a component as a Verilog module.
//-----------------------------------------------------------------------------

#include "ComponentVerilogWriter.h"

#include <Plugins/VerilogGenerator/ModelParameterVerilogWriter/ModelParameterVerilogWriter.h>
#include <Plugins/VerilogGenerator/VerilogPortWriter/VerilogPortWriter.h>

#include <Plugins/VerilogGenerator/CommentWriter/CommentWriter.h>











#include <Plugins/VerilogImport/VerilogSyntax.h>
#include <Plugins/common/PortSorter/InterfaceDirectionNameSorter.h>

#include <IPXACTModels/common/GenericVendorExtension.h>

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::ComponentVerilogWriter
//-----------------------------------------------------------------------------
ComponentVerilogWriter::ComponentVerilogWriter(QSharedPointer<MetaComponent> component,
    bool useInterfaces) :
component_(component),
useInterfaces_(useInterfaces),
childWriters_(),
sorter_(new InterfaceDirectionNameSorter)
{

}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::~ComponentVerilogWriter
//-----------------------------------------------------------------------------
ComponentVerilogWriter::~ComponentVerilogWriter()
{
    childWriters_.clear();
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::write
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::write(QTextStream& outputStream) const
{
    if (nothingToWrite())
    {
        return;
    }

    writeModuleDeclaration(outputStream);

    writeInternalWiresAndComponentInstances(outputStream);

	if (implementation_)
    {
        // Implementing -> may need remap states.
        writeRemapSates(outputStream);

		// If an implementation exists, there must be a warning about overwriting as well.
#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))		
		outputStream << "// " << VerilogSyntax::TAG_OVERRIDE << Qt::endl;
#else
        outputStream << "// " << VerilogSyntax::TAG_OVERRIDE << endl;    //. not surported Qt.5.14 부터 지원
#endif
        implementation_->write(outputStream);
	}
		
	writeModuleEnd(outputStream);

	if (postModule_)
	{
		postModule_->write(outputStream);
	}
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::setImplementation
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::setImplementation(QSharedPointer<TextBodyWriter> implementation)
{
	implementation_ = implementation;
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::setPostModule
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::setPostModule(QSharedPointer<TextBodyWriter> postModule)
{
	postModule_ = postModule;
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::nothingToWrite
//-----------------------------------------------------------------------------
bool ComponentVerilogWriter::nothingToWrite() const
{
    return component_.isNull();
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writeModuleDeclaration()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeModuleDeclaration(QTextStream& outputStream) const
{
    outputStream << "module " << VerilogSyntax::legalizeName(component_->getModuleName());
    
    writeParameterDeclarations(outputStream);

    writePortDeclarations(outputStream);     
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writeParameterDeclarations()
// Changed: 28.11.2026 — Emit only parameters whose resolve is user.
// immediate, generated, and an empty resolve are omitted. No user parameters
// means no #() block. The comma follows the last user parameter, not the
// last parameter in the full list.
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeParameterDeclarations(QTextStream& outputStream) const
{
    // Module parameters are the user-resolved rows only. Added: 28.11.2026
    QList<QSharedPointer<AL_IPXACTModels::Parameter>> userParameters;
    for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *component_->getMetaParameters())
    {
        if (parameter && parameter->getValueResolve() == QLatin1String("user"))
        {
            userParameters.append(parameter);
        }
    }

    if (userParameters.isEmpty())
    {
        return;
    }
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    outputStream << " #(" << Qt::endl;
#else	
    outputStream << " #(" << endl;    //. not surported Qt.5.14 부터 지원
#endif	

    for (qsizetype parameterIndex = 0; parameterIndex < userParameters.size(); ++parameterIndex)
    {
        const bool isLastParameter = parameterIndex == userParameters.size() - 1;
        writeParameter(outputStream, userParameters.at(parameterIndex), isLastParameter);
    }

    outputStream << ") ";
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writeParameter()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeParameter(QTextStream& outputStream, QSharedPointer<AL_IPXACTModels::Parameter> parameter,
    bool isLast) const
{
    outputStream << indentation();
    ModuleParameterVerilogWriter parameterWriter(parameter);
    parameterWriter.write(outputStream);

    if (!isLast)
    {
        outputStream << ",";
    }

    CommentWriter descriptionWriter(parameter->description());
    descriptionWriter.setIndent(4);
    descriptionWriter.write(outputStream);

    if (parameter->description().isEmpty())
    {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))	
        outputStream << Qt::endl;
#else		
        outputStream << endl;    //. not surported Qt.5.14 부터 지원
#endif	
    }
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::indentation()
//-----------------------------------------------------------------------------
QString ComponentVerilogWriter::indentation(int depth /*= 1*/) const
{
    QString indent = "    ";

    return indent.repeated(depth);
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writePortDeclarations()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writePortDeclarations(QTextStream& outputStream) const
{
    QString previousInterfaceName = "";

    outputStream << "(";

    // Pick the ports in sorted order.
    QList<QSharedPointer<AL_IPXACTModels::Port> > ports = sorter_->sortedPorts(component_->getComponent());

    foreach(QSharedPointer<AL_IPXACTModels::Port> cPort, ports)
    {
        if (cPort->getDirection() == AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM || cPort->getTransactional())
        {
            ports.removeOne(cPort);
        }
    }

    foreach(QSharedPointer<AL_IPXACTModels::Port> cPort, ports)
    {
        QSharedPointer<MetaPort> mPort = component_->getPorts()->value(cPort->name());

        if (!mPort || mPort->isTransactional_)
        {
            // TODO: error
            continue;
        }

        QString interfaceName;
        QString interfaceDescription;
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > busInterfaces =
            component_->getComponent()->getInterfacesUsedByPort(cPort->name());

        if (busInterfaces->count() < 1 )
        {
            interfaceName = "none";
        }
        else if (useInterfaces_)
        {
            continue;
        }
        else
        {
            if (busInterfaces->count() == 1)
            {
                interfaceName  = busInterfaces->first()->name();
                interfaceDescription = busInterfaces->first()->description();
            }
            else
            {
                interfaceName = "several";
            }
        }

        writeInterfaceIntroduction(interfaceName, interfaceDescription, previousInterfaceName, outputStream);
        bool lastPortToWrite = cPort == ports.last();
        writePort(outputStream, mPort, lastPortToWrite);
    }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))    
    outputStream << ");" << Qt::endl;
#else	
    outputStream << ");" << endl;    //. not surported Qt.5.14 부터 지원
#endif	
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writeInterfaceIntroduction()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeInterfaceIntroduction(QString const& interfaceName, QString const& interfaceDescription,
    QString& previousInterfaceName, QTextStream& outputStream) const
{
    if (previousInterfaceName.compare(interfaceName) != 0)
    {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))	
        outputStream << Qt::endl;
#else
        outputStream << endl;
#endif		

        if (interfaceName == "none")
        {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))	
            outputStream << indentation() << "// These ports are not in any interface" << Qt::endl;
#else
            outputStream << indentation() << "// These ports are not in any interface" << endl;
#endif			
        }
        else if (interfaceName == "several")
        {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))		
            outputStream << indentation() << "// There ports are contained in many interfaces" << Qt::endl;
#else
            outputStream << indentation() << "// There ports are contained in many interfaces" << endl;
#endif			
        }
        else
        {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))		
            outputStream << indentation() << "// Interface: " << interfaceName << Qt::endl;
#else
            outputStream << indentation() << "// Interface: " << interfaceName << endl;
#endif			

            if (!interfaceDescription.isEmpty())
            {
                CommentWriter descriptionWriter(interfaceDescription);
                descriptionWriter.setIndent(4);
                descriptionWriter.write(outputStream);
            }
        }        
        previousInterfaceName = interfaceName;                
    }
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writePort()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writePort(QTextStream& outputStream, QSharedPointer<MetaPort> port, bool isLast) const
{
    outputStream << indentation();

    VerilogPortWriter writer(port);
    writer.write(outputStream);

    if (!isLast)
    {
        outputStream << ",";
    }

    CommentWriter descriptionWriter(port->port_->description());
    descriptionWriter.setIndent(4);
    descriptionWriter.write(outputStream);

    if (port->port_->description().isEmpty())
    {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))	
        outputStream << Qt::endl;
#else
        outputStream << endl;
#endif		
    }
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writeInternalWiresAndComponentInstances()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeInternalWiresAndComponentInstances(QTextStream& outputStream) const
{
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    outputStream << Qt::endl;
#else
    outputStream << endl;
#endif

    WriterGroup::write(outputStream);
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter:writeRemapSates()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeRemapSates(QTextStream& outputStream) const
{
    if (component_->getRemapStates()->isEmpty())
    {
       return;
    }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    outputStream << indentation() << "// Remap states:" << Qt::endl;
#else
     outputStream << indentation() << "// Remap states:" << endl;
#endif	

    foreach (QSharedPointer<FormattedRemapState> grms, *component_->getRemapStates())
    {
        QString condition;

        QSharedPointer<QPair<QSharedPointer<AL_IPXACTModels::Port>, QString> > parsedPort;
        foreach (parsedPort, grms->ports_)
        {
            condition += "(" + parsedPort->first->name() + " == " + parsedPort->second + ")";

            if (parsedPort != grms->ports_.last())
            {
                condition += " && ";
            }
        }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
        outputStream << indentation() << "`define " << grms->state_->name() << " " << condition << Qt::endl;
#else
        outputStream << indentation() << "`define " << grms->state_->name() << " " << condition << endl;
#endif
		
    }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    outputStream << Qt::endl;
#else
    outputStream << endl;
#endif
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::writeModuleEnd()
//-----------------------------------------------------------------------------
void ComponentVerilogWriter::writeModuleEnd(QTextStream& outputStream) const
{
    // Changed: 28.11.2026 — Include AWM:verilogFooter before endmodule so a
    // regenerated module keeps its Verilator public functions.
    QString const footerFile = verilogFooterFile();
    if (!footerFile.isEmpty())
    {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
        outputStream << "`include \"" << footerFile << "\"" << Qt::endl;
#else
        outputStream << "`include \"" << footerFile << "\"" << endl;
#endif
    }

#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    outputStream << "endmodule" << Qt::endl;
#else
    outputStream << "endmodule" << endl;
#endif	
}

//-----------------------------------------------------------------------------
// Function: ComponentVerilogWriter::verilogFooterFile()
// Date: 28.11.2026
//-----------------------------------------------------------------------------
QString ComponentVerilogWriter::verilogFooterFile() const
{
    if (!component_ || !component_->getComponent())
    {
        return QString();
    }

    for (QSharedPointer<AL_IPXACTModels::VendorExtension> extension :
        *component_->getComponent()->getVendorExtensions())
    {
        QSharedPointer<AL_IPXACTModels::GenericVendorExtension> generic =
            extension.dynamicCast<AL_IPXACTModels::GenericVendorExtension>();
        if (generic && generic->nameSpace() == QLatin1String("AWM") &&
            generic->name() == QLatin1String("verilogFooter"))
        {
            return generic->value().trimmed();
        }
    }

    return QString();
}

} // namespace AL_Plugins
