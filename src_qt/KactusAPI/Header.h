#pragma once

// --- Foundation / utilities (no KactusAPI class inheritance between them) ---
#include <KactusAPI/version.h>
#include <KactusAPI/utils.h>
#include <KactusAPI/VersionHelper.h>
#include <KactusAPI/DocumentFileAccess.h>
#include <KactusAPI/TagManager.h>
#include <KactusAPI/ExpressionFormatter.h>
#include <KactusAPI/ExpressionSupport.h>
#include <KactusAPI/BusInterfaceUtilities.h>
#include <KactusAPI/BusInterfaceInterfaceFactory.h>
#include <KactusAPI/FieldExpressionsGatherer.h>
#include <KactusAPI/RegisterExpressionsGatherer.h>
#include <KactusAPI/RegisterFileExpressionsGatherer.h>
#include <KactusAPI/HighlightSource.h>
#include <KactusAPI/SystemVerilogSyntax.h>
#include <KactusAPI/KactusColors.h>
#include <KactusAPI/ImportColors.h>
#include <KactusAPI/FileHandler.h>
#include <KactusAPI/PluginManager.h>
#include <KactusAPI/Project.h>
#include <KactusAPI/KactusAPI.h>

// --- Message ---
#include <KactusAPI/MessageMediator.h>
#include <KactusAPI/ConsoleMediator.h>

// --- Expression parser (parent before child) ---
#include <KactusAPI/ExpressionParser.h>
#include <KactusAPI/SystemVerilogExpressionParser.h>
#include <KactusAPI/NullParser.h>
#include <KactusAPI/IPXactSystemVerilogParser.h>

// --- Parameter finder (parent before child) ---
#include <KactusAPI/ParameterFinder.h>
#include <KactusAPI/ComponentParameterFinder.h>
#include <KactusAPI/ComponentInstantiationParameterFinder.h>
#include <KactusAPI/ComponentAndInstantiationsParameterFinder.h>
#include <KactusAPI/ListParameterFinder.h>
#include <KactusAPI/MultipleParameterFinder.h>
#include <KactusAPI/ParameterCache.h>
#include <KactusAPI/ParametersInterface.h>

// --- Plugin (parent before child) ---
#include <KactusAPI/IPlugin.h>
#include <KactusAPI/IPluginUtility.h>
#include <KactusAPI/PluginUtilityAdapter.h>
#include <KactusAPI/ImportPlugin.h>
#include <KactusAPI/IncludeImportPlugin.h>
#include <KactusAPI/IGeneratorPlugin.h>
#include <KactusAPI/ISourceAnalyzerPlugin.h>

// --- Library / project handlers (parent before child) ---
#include <KactusAPI/LibraryInterface.h>
#include <KactusAPI/GlobalLibraryHandler.h>
#include <KactusAPI/ProjectDesignHandler.h>
#include <KactusAPI/LibraryItem.h>
#include <KactusAPI/hierarchyitem.h>

// --- IP-XACT interface hierarchy (parent before child) ---
#include <KactusAPI/CommonInterface.h>
#include <KactusAPI/ParameterizableInterface.h>
#include <KactusAPI/NameGroupInterface.h>
#include <KactusAPI/AbstractionTypeInterface.h>
#include <KactusAPI/AbstractParameterInterface.h>
#include <KactusAPI/ModuleParameterInterface.h>
#include <KactusAPI/MasterPortInterface.h>
#include <KactusAPI/PortAbstractionInterface.h>
#include <KactusAPI/BusInterfaceInterface.h>
#include <KactusAPI/ComponentInstantiationInterface.h>
#include <KactusAPI/FieldInterface.h>
#include <KactusAPI/FileInterface.h>
#include <KactusAPI/FileSetInterface.h>
#include <KactusAPI/MemoryMapInterface.h>
#include <KactusAPI/RegisterInterface.h>
#include <KactusAPI/ResetInterface.h>
#include <KactusAPI/TransparentBridgeInterface.h>
#include <KactusAPI/PortsInterface.h>
#include <KactusAPI/FileBuilderInterface.h>
#include <KactusAPI/MemoryBlockInterface.h>
#include <KactusAPI/AddressBlockInterface.h>
#include <KactusAPI/SubspaceMapInterface.h>

// --- Import / highlight (parent before child) ---
#include <KactusAPI/Highlighter.h>
#include <KactusAPI/ImportHighlighter.h>
#include <KactusAPI/ImportRunner.h>

#include <KactusAPI/Validators/Header.h>
#include <KactusAPI/utilities/BusDefinitionUtils.h>


