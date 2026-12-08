#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: WirePortsEditorConstructor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2019
//
// Description:
// Constructs wire ports editor items.
//-----------------------------------------------------------------------------

#include "WirePortsEditorConstructor.h"




#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/ports/PortsViewWire.h>
#include <UI/Editor/ComponentEditor/ports/WirePortsModel.h>
#include <UI/Editor/ComponentEditor/ports/WirePortsFilter.h>
#include <UI/Editor/ComponentEditor/ports/WirePortsDelegate.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: WirePortsEditorConstructor::constructModel()
    //-----------------------------------------------------------------------------
    PortsModel* WirePortsEditorConstructor::constructModel(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface, QSharedPointer<AL_KactusAPI::PortAbstractionInterface> signalInterface,
        QSortFilterProxyModel* filter, QObject* parent) const
    {
        WirePortsModel* wireModel =
            new WirePortsModel(parameterFinder, portsInterface, signalInterface, filter, parent);

        return wireModel;
    }

    //-----------------------------------------------------------------------------
    // Function: WirePortsEditorConstructor::constructFilter()
    //-----------------------------------------------------------------------------
    PortsFilter* WirePortsEditorConstructor::constructFilter(QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface,
        QObject* parent) const
    {
        WirePortsFilter* wireFilter = new WirePortsFilter(portsInterface, parent);
        return wireFilter;
    }

    //-----------------------------------------------------------------------------
    // Function: WirePortsEditorConstructor::constructView()
    // Changed: 03.09.2026 — Instantiate PortsViewWire instead of PortsView.
    //-----------------------------------------------------------------------------
    PortsView* WirePortsEditorConstructor::constructView(QString const& defaultPath,
        AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget* parent) const
    {
        PortsView* view = new PortsViewWire(busInterface, parent);

        view->SetDefaultCsvExportPath(defaultPath);
        // Changed: 09.09.2026 — Shared Export.xlsx + Physical_Ports_Wire sheet.
        QFileInfo const csvInfo(defaultPath);
        view->SetDefaultExcelExportPath(csvInfo.absolutePath() + QStringLiteral("/Export.xlsx"));
        view->SetExcelSheetName(QStringLiteral("Physical_Ports_Wire"));
        view->setAllowImportExport(true);
        view->setAlternatingRowColors(false);
        view->setSortingEnabled(true);
        view->setItemsDraggable(false);
        view->setFitColumnsToContent(false);

        return view;
    }

    //-----------------------------------------------------------------------------
    // Function: WirePortsEditorConstructor::constructDelegate()
    //-----------------------------------------------------------------------------
    PortsDelegate* WirePortsEditorConstructor::constructDelegate(QSharedPointer<AL_IPXACTModels::Component> component,
        ParameterCompleter* parameterCompleter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator, QObject* parent) const
    {
        WirePortsDelegate* wireDelegate = new WirePortsDelegate(
            component, parameterCompleter, parameterFinder, portValidator->getTypeValidator(), parent);

        return wireDelegate;
    }

}; // end of 'namespace AL_UI'