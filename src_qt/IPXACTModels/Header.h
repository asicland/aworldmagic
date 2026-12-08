#pragma once

#include <AL_Comm/VLNV.h>

#include <IPXACTModels/generaldeclarations.h>
#include <IPXACTModels/ipxactmodels_global.h>


// common — base types
#include <IPXACTModels/common/VendorExtension.h>

// kactusExtensions
#include <IPXACTModels/kactusExtensions/Kactus2Group.h>
#include <IPXACTModels/kactusExtensions/Kactus2Position.h>
#include <IPXACTModels/kactusExtensions/Kactus2Placeholder.h>
#include <IPXACTModels/kactusExtensions/Kactus2Value.h>
#include <IPXACTModels/kactusExtensions/KactusAttribute.h>

// common — base types
#include <IPXACTModels/common/Extendable.h>
#include <IPXACTModels/common/NameGroup.h>
#include <IPXACTModels/common/Range.h>
#include <IPXACTModels/common/BuildModel.h>
#include <IPXACTModels/common/CommonItemsReader.h>
#include <IPXACTModels/common/CommonItemsWriter.h>
#include <IPXACTModels/common/Enumeration.h>
#include <IPXACTModels/common/TagData.h>
#include <IPXACTModels/common/ConfigurableElementValue.h>
#include <IPXACTModels/common/PartSelect.h>
#include <IPXACTModels/common/PresenceTypes.h>
#include <IPXACTModels/common/Qualifier.h>
#include <IPXACTModels/common/DirectionTypes.h>
#include <IPXACTModels/common/FileTypes.h>
#include <IPXACTModels/common/TransactionalTypes.h>
#include <IPXACTModels/common/AccessTypes.h>
#include <IPXACTModels/common/BooleanValue.h>
#include <IPXACTModels/common/ClockUnit.h>
#include <IPXACTModels/common/TimingConstraint.h>
#include <IPXACTModels/common/CellSpecification.h>
#include <IPXACTModels/common/Vector.h>
#include <IPXACTModels/common/Array.h>

// common — derived types
#include <IPXACTModels/common/Document.h>
#include <IPXACTModels/common/Protocol.h>
#include <IPXACTModels/common/Parameter.h>
#include <IPXACTModels/common/Assertion.h>
#include <IPXACTModels/common/NameValuePair.h>
#include <IPXACTModels/common/FileBuilder.h>
#include <IPXACTModels/common/ConfigurableVLNVReference.h>
#include <IPXACTModels/common/GenericVendorExtension.h>
#include <IPXACTModels/common/ModuleParameter.h>

// common — readers / writers
#include <IPXACTModels/common/DocumentReader.h>
#include <IPXACTModels/common/DocumentWriter.h>
#include <IPXACTModels/common/ProtocolReader.h>
#include <IPXACTModels/common/ProtocolWriter.h>
#include <IPXACTModels/common/ParameterReader.h>
#include <IPXACTModels/common/NameGroupReader.h>
#include <IPXACTModels/common/NameGroupWriter.h>
#include <IPXACTModels/common/FileBuilderReader.h>
#include <IPXACTModels/common/FileBuilderWriter.h>
#include <IPXACTModels/common/ModuleParameterReader.h>
#include <IPXACTModels/common/ModuleParameterWriter.h>


// AbstractionDefinition
#include <IPXACTModels/AbstractionDefinition/WirePort.h>
#include <IPXACTModels/AbstractionDefinition/TransactionalPort.h>
#include <IPXACTModels/AbstractionDefinition/WireAbstraction.h>
#include <IPXACTModels/AbstractionDefinition/TransactionalAbstraction.h>
#include <IPXACTModels/AbstractionDefinition/PortAbstraction.h>
#include <IPXACTModels/AbstractionDefinition/AbstractionDefinition.h>
#include <IPXACTModels/AbstractionDefinition/AbstractionDefinitionReader.h>
#include <IPXACTModels/AbstractionDefinition/AbstractionDefinitionWriter.h>
#include <IPXACTModels/AbstractionDefinition/WireAbstractionWriter.h>
#include <IPXACTModels/AbstractionDefinition/TransactionalAbstractionWriter.h>

// BusDefinition
#include <IPXACTModels/BusDefinition/BusDefinition.h>
#include <IPXACTModels/BusDefinition/BusDefinitionReader.h>
#include <IPXACTModels/BusDefinition/BusDefinitionWriter.h>


// Catalog
#include <IPXACTModels/Catalog/IpxactFile.h>
#include <IPXACTModels/Catalog/Catalog.h>
#include <IPXACTModels/Catalog/CatalogReader.h>
#include <IPXACTModels/Catalog/CatalogWriter.h>


// Component — bus / channel
#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/RemapPort.h>
#include <IPXACTModels/Component/RemapState.h>
#include <IPXACTModels/Component/IndirectInterface.h>
#include <IPXACTModels/Component/Channel.h>

// Component — ports, views, files, instantiations
#include <IPXACTModels/Component/WireTypeDef.h>
#include <IPXACTModels/Component/Wire.h>
#include <IPXACTModels/Component/Transactional.h>
#include <IPXACTModels/Component/Port.h>
#include <IPXACTModels/Component/View.h>
#include <IPXACTModels/Component/BuildCommand.h>
#include <IPXACTModels/Component/File.h>
#include <IPXACTModels/Component/FileSet.h>
#include <IPXACTModels/Component/ComponentGenerator.h>
#include <IPXACTModels/Component/Cpu.h>
#include <IPXACTModels/Component/ComponentInstantiation.h>
#include <IPXACTModels/Component/DesignInstantiation.h>
#include <IPXACTModels/Component/DesignConfigurationInstantiation.h>
#include <IPXACTModels/Component/OtherClockDriver.h>
#include <IPXACTModels/Component/ResetType.h>

// Component — leaf / helper types
#include <IPXACTModels/Component/Model.h>
#include <IPXACTModels/Component/Choice.h>
#include <IPXACTModels/Component/PortMap.h>
#include <IPXACTModels/Component/TransparentBridge.h>
#include <IPXACTModels/Component/AbstractionType.h>
#include <IPXACTModels/Component/MasterInterface.h>
#include <IPXACTModels/Component/SlaveInterface.h>
#include <IPXACTModels/Component/MirroredSlaveInterface.h>

// Component — memory map hierarchy
#include <IPXACTModels/Component/MemoryMapBase.h>
#include <IPXACTModels/Component/MemoryBlockBase.h>
#include <IPXACTModels/Component/AddressBlock.h>
#include <IPXACTModels/Component/SubSpaceMap.h>
#include <IPXACTModels/Component/AddressSpace.h>
#include <IPXACTModels/Component/Segment.h>
#include <IPXACTModels/Component/MemoryRemap.h>
#include <IPXACTModels/Component/MemoryMap.h>
#include <IPXACTModels/Component/MemoryMapReader.h>
#include <IPXACTModels/Component/MemoryMapWriter.h>

// Component — register hierarchy
#include <IPXACTModels/Component/RegisterBase.h>
#include <IPXACTModels/Component/RegisterDefinition.h>
#include <IPXACTModels/Component/RegisterFile.h>
#include <IPXACTModels/Component/Register.h>
#include <IPXACTModels/Component/AlternateRegister.h>
#include <IPXACTModels/Component/FieldReset.h>
#include <IPXACTModels/Component/Field.h>
#include <IPXACTModels/Component/EnumeratedValue.h>
#include <IPXACTModels/Component/WriteValueConstraint.h>

// Component — document root
#include <IPXACTModels/Component/Component.h>

// Component — readers / writers
#include <IPXACTModels/Component/MemoryMapBaseReader.h>
#include <IPXACTModels/Component/MemoryBlockBaseReader.h>
#include <IPXACTModels/Component/AddressBlockReader.h>
#include <IPXACTModels/Component/SubspaceMapReader.h>
#include <IPXACTModels/Component/MemoryMapBaseWriter.h>
#include <IPXACTModels/Component/MemoryBlockBaseWriter.h>
#include <IPXACTModels/Component/AddressBlockWriter.h>
#include <IPXACTModels/Component/SubSpaceMapWriter.h>
#include <IPXACTModels/Component/ComponentReader.h>
#include <IPXACTModels/Component/ComponentWriter.h>
#include <IPXACTModels/Component/PortReader.h>
#include <IPXACTModels/Component/ViewReader.h>
#include <IPXACTModels/Component/BusInterfaceReader.h>
#include <IPXACTModels/Component/ChannelReader.h>
#include <IPXACTModels/Component/RemapStateReader.h>
#include <IPXACTModels/Component/AddressSpaceReader.h>
#include <IPXACTModels/Component/InstantiationsReader.h>
#include <IPXACTModels/Component/ComponentGeneratorReader.h>
#include <IPXACTModels/Component/ChoiceReader.h>
#include <IPXACTModels/Component/FileSetReader.h>
#include <IPXACTModels/Component/CPUReader.h>
#include <IPXACTModels/Component/OtherClockDriverReader.h>
#include <IPXACTModels/Component/IndirectInterfaceReader.h>
#include <IPXACTModels/Component/RegisterReader.h>
#include <IPXACTModels/Component/RegisterWriter.h>
#include <IPXACTModels/Component/FieldReader.h>
#include <IPXACTModels/Component/FieldWriter.h>
#include <IPXACTModels/Component/EnumeratedValueWriter.h>


// Design
#include <IPXACTModels/Design/PortReference.h>
#include <IPXACTModels/Design/ComponentInstance.h>
#include <IPXACTModels/Design/MonitorInterconnection.h>
#include <IPXACTModels/Design/HierInterface.h>
#include <IPXACTModels/Design/Interconnection.h>
#include <IPXACTModels/Design/AdHocConnection.h>
#include <IPXACTModels/Design/ActiveInterface.h>
#include <IPXACTModels/Design/Design.h>
#include <IPXACTModels/Design/DesignReader.h>
#include <IPXACTModels/Design/DesignWriter.h>
#include <IPXACTModels/Design/ComponentInstanceWriter.h>

// designConfiguration
#include <IPXACTModels/designConfiguration/ViewConfiguration.h>
#include <IPXACTModels/designConfiguration/InterconnectionConfiguration.h>
#include <IPXACTModels/designConfiguration/DesignConfiguration.h>
#include <IPXACTModels/designConfiguration/DesignConfigurationReader.h>
#include <IPXACTModels/designConfiguration/DesignConfigurationWriter.h>


// kactusExtensions
#include <IPXACTModels/kactusExtensions/ComProperty.h>
#include <IPXACTModels/kactusExtensions/ColumnTypes.h>
#include <IPXACTModels/kactusExtensions/ColumnDesc.h>
#include <IPXACTModels/kactusExtensions/InterfaceGraphicsData.h>
#include <IPXACTModels/kactusExtensions/ApiInterface.h>
#include <IPXACTModels/kactusExtensions/ComInterface.h>
#include <IPXACTModels/kactusExtensions/SystemView.h>
#include <IPXACTModels/kactusExtensions/FileDependency.h>
#include <IPXACTModels/kactusExtensions/ApiDefinition.h>
#include <IPXACTModels/kactusExtensions/ComDefinition.h>
#include <IPXACTModels/kactusExtensions/ApiInterconnection.h>
#include <IPXACTModels/kactusExtensions/ComInterconnection.h>
#include <IPXACTModels/kactusExtensions/ApiDefinitionReader.h>
#include <IPXACTModels/kactusExtensions/ComDefinitionReader.h>
#include <IPXACTModels/kactusExtensions/ApiDefinitionWriter.h>
#include <IPXACTModels/kactusExtensions/ComDefinitionWriter.h>
#include <IPXACTModels/kactusExtensions/ConnectionRoute.h>

// utilities
#include <IPXACTModels/utilities/XmlUtils.h>
#include <IPXACTModels/utilities/Search.h>
#include <IPXACTModels/utilities/ComponentSearch.h>