#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: TransactionalPortsEditorConstructor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2019
//
// Description:
// Constructs transactional ports editor items.
//-----------------------------------------------------------------------------

#include "TransactionalPortsEditorConstructor.h"




#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/ports/PortsViewTransaction.h>
#include <UI/Editor/ComponentEditor/ports/TransactionalPortsFilter.h>
#include <UI/Editor/ComponentEditor/ports/TransactionalPortsDelegate.h>
#include <UI/Editor/ComponentEditor/ports/TransactionalPortsModel.h>

namespace AL_UI
{


    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsEditorConstructor::constructModel()
    //-----------------------------------------------------------------------------
    PortsModel* TransactionalPortsEditorConstructor::constructModel(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface, QSharedPointer<AL_KactusAPI::PortAbstractionInterface> signalInterface,
        QSortFilterProxyModel* filter, QObject* parent) const
    {
        TransactionalPortsModel* transactionalModel =
            new TransactionalPortsModel(parameterFinder, portsInterface, signalInterface, filter, parent);

        return transactionalModel;
    }

    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsEditorConstructor::constructFilter()
    //-----------------------------------------------------------------------------
    PortsFilter* TransactionalPortsEditorConstructor::constructFilter(QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface,
        QObject* parent) const
    {
        TransactionalPortsFilter* transactionalFilter = new TransactionalPortsFilter(portsInterface, parent);
        return transactionalFilter;
    }

    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsEditorConstructor::constructView()
    // Changed: 03.09.2026 — Instantiate PortsViewTransaction instead of PortsView.
    //-----------------------------------------------------------------------------
    PortsView* TransactionalPortsEditorConstructor::constructView(QString const& defaultPath,
        AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget* parent) const
    {
        PortsView* view = new PortsViewTransaction(busInterface, parent);

        view->SetDefaultCsvExportPath(defaultPath);
        // Changed: 09.09.2026 — Shared Export.xlsx + Physical_Ports_Transactional sheet.
        QFileInfo const csvInfo(defaultPath);
        view->SetDefaultExcelExportPath(csvInfo.absolutePath() + QStringLiteral("/Export.xlsx"));
        view->SetExcelSheetName(QStringLiteral("Physical_Ports_Transactional"));
        view->setAllowImportExport(true);
        view->setAlternatingRowColors(false);
        view->setSortingEnabled(true);
        view->setItemsDraggable(false);
        view->setFitColumnsToContent(false);

        return view;
    }

    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsEditorConstructor::constructDelegate()
    //-----------------------------------------------------------------------------
    PortsDelegate* TransactionalPortsEditorConstructor::constructDelegate(QSharedPointer<AL_IPXACTModels::Component> component,
        ParameterCompleter* parameterCompleter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator, QObject* parent) const
    {
        TransactionalPortsDelegate* transactionalDelegate = new TransactionalPortsDelegate(
            component, parameterCompleter, parameterFinder, portValidator->getTypeValidator(), parent);

        return transactionalDelegate;
    }

}; // end of 'namespace AL_UI'