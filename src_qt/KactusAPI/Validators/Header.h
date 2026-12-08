// Component — validators (base validators before derived)
#include <KactusAPI/Validators/ValidateModelUsings.h>
#include <KactusAPI/Validators/Component/MemoryBlockValidator.h>
#include <KactusAPI/Validators/Component/RegisterBaseValidator.h>
#include <KactusAPI/Validators/Component/MemoryMapBaseValidator.h>
#include <KactusAPI/Validators/Component/AddressBlockValidator.h>
#include <KactusAPI/Validators/Component/SubspaceMapValidator.h>
#include <KactusAPI/Validators/Component/MemoryMapValidator.h>
#include <KactusAPI/Validators/Component/RegisterValidator.h>
#include <KactusAPI/Validators/Component/RegisterFileValidator.h>
#include <KactusAPI/Validators/Component/PortMapValidator.h>
#include <KactusAPI/Validators/Component/AbstractionTypeValidator.h>
#include <KactusAPI/Validators/Component/BusInterfaceValidator.h>
#include <KactusAPI/Validators/Component/IndirectInterfaceValidator.h>
#include <KactusAPI/Validators/Component/ChannelValidator.h>
#include <KactusAPI/Validators/Component/RemapStateValidator.h>
#include <KactusAPI/Validators/Component/AddressSpaceValidator.h>
#include <KactusAPI/Validators/Component/FieldValidator.h>
#include <KactusAPI/Validators/Component/EnumeratedValueValidator.h>
#include <KactusAPI/Validators/Component/ViewValidator.h>
#include <KactusAPI/Validators/Component/InstantiationsValidator.h>
#include <KactusAPI/Validators/Component/PortValidator.h>
#include <KactusAPI/Validators/Component/PortTypeValidator.h>
#include <KactusAPI/Validators/Component/ComponentGeneratorValidator.h>
#include <KactusAPI/Validators/Component/ChoiceValidator.h>
#include <KactusAPI/Validators/Component/FileSetValidator.h>
#include <KactusAPI/Validators/Component/FileValidator.h>
#include <KactusAPI/Validators/Component/CPUValidator.h>
#include <KactusAPI/Validators/Component/OtherClockDriverValidator.h>
#include <KactusAPI/Validators/Component/ComponentValidator.h>
#include <KactusAPI/Validators/Component/MemoryReserve.h>

// validators
#include <KactusAPI/Validators/common/ValueFormatter.h>
#include <KactusAPI/Validators/common/NMTokenValidator.h>
#include <KactusAPI/Validators/common/namevalidator.h>
#include <KactusAPI/Validators/common/ParameterValidator.h>
#include <KactusAPI/Validators/common/ProtocolValidator.h>
#include <KactusAPI/Validators/common/CellSpecificationValidator.h>
#include <KactusAPI/Validators/common/TimingConstraintValidator.h>
#include <KactusAPI/Validators/common/AssertionValidator.h>

#include <KactusAPI/Validators/AbstractionDefinition/AbstractionDefinitionValidator.h>
#include <KactusAPI/Validators/BusDefinition/BusDefinitionValidator.h>


#include <KactusAPI/Validators/Design/ComponentInstanceValidator.h>
#include <KactusAPI/Validators/Design/InterconnectionValidator.h>
#include <KactusAPI/Validators/Design/AdHocConnectionValidator.h>
#include <KactusAPI/Validators/Design/DesignValidator.h>

#include <KactusAPI/Validators/designConfiguration/InterconnectionConfigurationValidator.h>
#include <KactusAPI/Validators/designConfiguration/ViewConfigurationValidator.h>
#include <KactusAPI/Validators/designConfiguration/DesignConfigurationValidator.h>


#include <KactusAPI/Validators/Catalog/CatalogValidator.h>

#include <KactusAPI/Validators/kactusExtensions/SystemViewConfigurationValidator.h>
#include <KactusAPI/Validators/kactusExtensions/SystemDesignConfigurationValidator.h>

#include <KactusAPI/Validators/Document/DocumentValidator.h>
#include <KactusAPI/Validators/ValidateAliases.h>

