#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: PortsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 31.03.2011
//
// Description:
// Editor to edit the ports of a component.
//-----------------------------------------------------------------------------

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/ports/MasterPortsEditor.h>
#include <UI/Editor/ComponentEditor/ports/WirePortsEditorConstructor.h>
#include <UI/Editor/ComponentEditor/ports/TransactionalPortsEditorConstructor.h>

//#include <UI/Dialogs/NewBusDialog/NewBusDialog.h>
#include <UI/Widgets/summaryLabel/SummaryLabel.h>

#include <UI/wizards/BusInterfaceWizard/BusInterfaceWizard.h>
#include <UI/Dialogs/ImportEditorDialog/MetroImportFromRtlDialog.h>

#ifdef __AL_AWM_MODIFY__
#include <UI_View/ComponentEditor/ports/WirePortsTableSupport.h>
#endif

#include "PortsEditor.h"

namespace AL_UI
{

    static QString const WIREPORTS = QLatin1String("Wire ports");
    static QString const TRANSACTIONALPORTS = QLatin1String("Transactional ports");

    //-----------------------------------------------------------------------------
    // Function: PortsEditor::PortsEditor()
    //-----------------------------------------------------------------------------
    PortsEditor::PortsEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator, AL_KactusAPI::BusInterfaceInterface* busInterface,
        QWidget *parent):
    ItemEditor(component, handler, parent),
    component_(component),
    handler_(handler),
    // Changed: 09.09.2026 — Keep finder so ApplyImportedComponent can retarget after RTL import.
    _ParameterFinder(parameterFinder),
    wireEditor_(0),
#ifdef __AL_AWM_MODIFY__
    _WirePortsTableSupport(0),
#endif
    _WireTabPage(0),
    transactionalEditor_(0),
    portTabs_(new QTabWidget(this)),
    portsInterface_(),
    busInterface_(busInterface)
    {
	    const QString componentPath = handler->getDirectoryPath(component->getVlnv());
	    QString defaultPath = QString("%1/portListing.csv").arg(componentPath);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
        componentParametersModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(componentParametersModel);

        portsInterface_ =
            QSharedPointer<AL_KactusAPI::PortsInterface>(new AL_KactusAPI::PortsInterface(portValidator, expressionParser, expressionFormatter));
        portsInterface_->setPorts(component);

        QSharedPointer<AL_KactusAPI::PortAbstractionInterface> signalInterface(new AL_KactusAPI::PortAbstractionInterface());

        // Create container widget for wire editor tab
#ifdef __AL_AWM_MODIFY__
        QWidget* wireEditorContainer = new QWidget(this);
        QVBoxLayout* wireLayout = new QVBoxLayout(wireEditorContainer);
        wireLayout->setContentsMargins(0, 0, 0, 0);
        wireLayout->setSpacing(0);

        // Create text box
        //_WirePortsFilterTextBox = new QTextEdit(wireEditorContainer);
        //_WirePortsFilterTextBox->setPlaceholderText(tr("Enter notes or comments here..."));
        //_WirePortsFilterTextBox->setMaximumHeight(100);  // Adjust height as needed

        _WirePortsTableSupport = new UI_View::WirePortsTableSupport(wireEditorContainer);
#endif

        wireEditor_ = new MasterPortsEditor(component, handler, portsInterface_, signalInterface,
            new WirePortsEditorConstructor(), parameterFinder, portValidator, parameterCompleter, defaultPath,
            busInterface, this);

#ifdef __AL_AWM_MODIFY__
        // Add widgets to container layout
        wireLayout->addWidget(wireEditor_, 1);  // wireEditor_ takes most space
        wireLayout->addWidget(_WirePortsTableSupport, 0);  // TextBox at bottom
        // Changed: 03.09.2026 — Tab page is the filter container, not wireEditor_.
        _WireTabPage = wireEditorContainer;
#else
        _WireTabPage = wireEditor_;
#endif

        transactionalEditor_ = new MasterPortsEditor(component, handler, portsInterface_, signalInterface,
            new TransactionalPortsEditorConstructor(), parameterFinder, portValidator, parameterCompleter, defaultPath,
            busInterface, this);

        // Changed: 09.09.2026 — VLNV for shared Excel export success Metro Message on both port tabs.
        const QString componentVlnv = component->getVlnv().toString();
        wireEditor_->SetComponentVlnv(componentVlnv);
        transactionalEditor_->SetComponentVlnv(componentVlnv);

        connectSignals();

	    SummaryLabel* summaryLabel = new SummaryLabel(tr("Ports"), this);

        // Changed: 03.09.2026 — Use _WireTabPage so later tab lookups match addTab.
        portTabs_->addTab(_WireTabPage, getTabNameWithPortCount(WIREPORTS, wireEditor_->getAmountOfPorts()));
        portTabs_->addTab(transactionalEditor_,getTabNameWithPortCount(TRANSACTIONALPORTS, transactionalEditor_->getAmountOfPorts()));

	    // create the layout, add widgets to it
	    QVBoxLayout* layout = new QVBoxLayout(this);
 	    layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
        layout->addWidget(portTabs_);
	    layout->setContentsMargins(0, 0, 0, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::connectSignals()
    //-----------------------------------------------------------------------------
    void PortsEditor::connectSignals()
    {
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(wireEditor_, &ItemEditor::signalContentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(wireEditor_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(wireEditor_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(transactionalEditor_, &ItemEditor::signalContentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

        connect(wireEditor_, SIGNAL(createNewInteface(QStringList const&)),
            this, SLOT(onCreateNewInteface(QStringList const&)), Qt::UniqueConnection);
        connect(wireEditor_, SIGNAL(createInterface(QStringList const&)),
            this, SLOT(onCreateInterface(QStringList const&)), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(createNewInteface(QStringList const&)),
            this, SLOT(onCreateNewInteface(QStringList const&)), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(createInterface(QStringList const&)),
            this, SLOT(onCreateInterface(QStringList const&)), Qt::UniqueConnection);

        connect(wireEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(wireEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(wireEditor_, SIGNAL(changeExtensionsEditorItem(QModelIndex const&)),
            this, SLOT(changeExtensionsEditorItem(QModelIndex const&)), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(changeExtensionsEditorItem(QModelIndex const&)),
            this, SLOT(changeExtensionsEditorItem(QModelIndex const&)), Qt::UniqueConnection);

        connect(wireEditor_, SIGNAL(invalidateOtherFilter()),
            transactionalEditor_, SIGNAL(ivalidateThisFilter()), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(invalidateOtherFilter()),
            wireEditor_, SIGNAL(ivalidateThisFilter()), Qt::UniqueConnection);

        connect(portTabs_, SIGNAL(currentChanged(int)), this, SLOT(changeHelpFile()), Qt::UniqueConnection);

        connect(wireEditor_, SIGNAL(portCountChanged()), this, SLOT(redefineTabText()), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(portCountChanged()), this, SLOT(redefineTabText()), Qt::UniqueConnection);

#ifdef __AL_AWM_MODIFY__
        // Changed: 09.09.2026 — Wire/Transactional Import from RTL opens MetroImportFromRtlDialog here.
        connect(wireEditor_, SIGNAL(signalImportFromRtl()),
            this, SLOT(slotImportFromRtl()), Qt::UniqueConnection);
        connect(transactionalEditor_, SIGNAL(signalImportFromRtl()),
            this, SLOT(slotImportFromRtl()), Qt::UniqueConnection);
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::getTabNameWithPortCount()
    //-----------------------------------------------------------------------------
    QString PortsEditor::getTabNameWithPortCount(QString const& tabName, int const& portCount) const
    {
        QString tabText = tabName + QLatin1String(" (") + QString::number(portCount) + QLatin1Char(')');
        return tabText;
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::redefineTabText()
    // Changed: 03.09.2026 — Compare against _WireTabPage (container under AWM), not wireEditor_.
    //-----------------------------------------------------------------------------
    void PortsEditor::redefineTabText()
    {
        for (int i = 0; i < portTabs_->count(); ++i)
        {
            if (portTabs_->widget(i) == _WireTabPage)
            {
                int portCount = wireEditor_->getAmountOfPorts();
                portTabs_->setTabText(i, getTabNameWithPortCount(WIREPORTS, portCount));
            }
            else if (portTabs_->widget(i) == transactionalEditor_)
            {
                int portCount = transactionalEditor_->getAmountOfPorts();
                portTabs_->setTabText(i, getTabNameWithPortCount(TRANSACTIONALPORTS, portCount));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortsEditor::isValid()
    //-----------------------------------------------------------------------------
    bool PortsEditor::isValid() const
    {
        return wireEditor_->isValid() && transactionalEditor_->isValid();
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::refresh()
    //-----------------------------------------------------------------------------
    void PortsEditor::refresh()
    {
        wireEditor_->refresh();
        transactionalEditor_->refresh();
        busInterface_->setBusInterfaces(component_);
    }

    //-----------------------------------------------------------------------------
    // Function: PortsEditor::showEvent()
    //-----------------------------------------------------------------------------
    void PortsEditor::showEvent(QShowEvent* event)
    {
        ItemEditor::showEvent(event);
        changeHelpFile();
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::changeHelpFile()
    // Changed: 03.09.2026 — Compare against _WireTabPage (container under AWM), not wireEditor_.
    //-----------------------------------------------------------------------------
    void PortsEditor::changeHelpFile()
    {
        if (portTabs_->currentWidget() == _WireTabPage)
        {
            emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/wirePorts.html");
        }
        else
        {
            emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/transactionalPorts.html");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::setAllowImportExport()
    //-----------------------------------------------------------------------------
    void PortsEditor::setAllowImportExport(bool allow)
    {
        wireEditor_->setAllowImportExport(allow);
        transactionalEditor_->setAllowImportExport(allow);
    }

    //-----
    // Function: PortsEditor::ApplyPrjDockTabStyle()
    // Date: 10.09.2026
    // Same QSS as AWMWidget packageTabStyle (Prj-Design dock) for Import/Wizard ports.
    //-----
    void PortsEditor::ApplyPrjDockTabStyle()
    {
        // Match AWMWidget::setupLayout packageTabStyle — top radius 8, bottom 2.
        QString const packageTabStyle = QStringLiteral(
            "QTabWidget::pane {"
            "  border: 1px solid #c0c0c0;"
            "  background: white;"
            "  top: -1px;"
            "}"
            "QTabBar::tab {"
            "  background: #f0f0f0;"
            "  color: #333333;"
            "  border: 1px solid #c0c0c0;"
            "  border-bottom: 1px solid #c0c0c0;"
            "  padding: 6px 12px;"
            "  margin-left: 1px;"
            "  margin-right: 1px;"
            "  margin-top: 3px;"
            "  margin-bottom: 0px;"
            "  border-top-left-radius: 8px;"
            "  border-top-right-radius: 8px;"
            "  border-bottom-left-radius: 2px;"
            "  border-bottom-right-radius: 2px;"
            "  min-width: 60px;"
            "  font-weight: 500;"
            "}"
            "QTabBar::tab:selected {"
            "  background: white;"
            "  color: #000000;"
            "  border-left: 1px solid #222222;"
            "  border-right: 1px solid #222222;"
            "  border-top: 1px solid #222222;"
            "  font-weight: 600;"
            "}"
            "QTabBar::tab:hover:!selected {"
            "  background: #e8e8e8;"
            "  color: #0066cc;"
            "}"
            "QTabBar::tab:first {"
            "  margin-left: 10;"
            "}"
            "QTabBar::tab:last {"
            "  margin-right: 0;"
            "}");
        portTabs_->setStyleSheet(packageTabStyle);
    }

    //-----------------------------------------------------------------------------
    // Function: PortsEditor::setComponent()
    //-----------------------------------------------------------------------------
    void PortsEditor::setComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        component_ = component;

        portsInterface_->setPorts(component_);
        wireEditor_->setComponent(component);
        transactionalEditor_->setComponent(component);
        // Changed: 09.09.2026 — Keep Excel export success VLNV in sync when component changes.
        const QString componentVlnv = component->getVlnv().toString();
        wireEditor_->SetComponentVlnv(componentVlnv);
        transactionalEditor_->SetComponentVlnv(componentVlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: PortsEditor::onCreateNewInteface()
    //-----------------------------------------------------------------------------
    void PortsEditor::onCreateNewInteface(QStringList const& selectedPorts)
    {
#ifndef __AL_AWM_MODIFY__
        // Ask user for new bus definition VLNV.
        NewBusDialog dialog(handler_, this);
        if (dialog.exec() == QDialog::Rejected)
        {
            return;
        }

        // create the vlnvs that identify the bus definition and abstraction definition
        VLNV busVLNV = dialog.getVLNV();
        busVLNV.setType(VLNV::BUSDEFINITION);
    
        // remove the possible .busDef from the end of the name field
        VLNV absVLNV = busVLNV;
        QString absDefName = busVLNV.getName();
        absDefName = absDefName.remove(".busDef", Qt::CaseInsensitive);
        absVLNV.setName(absDefName + ".absDef");
        absVLNV.setType(VLNV::ABSTRACTIONDEFINITION);

        // by default the abs def and bus def are saved to same directory
        QString absDirectory = dialog.getPath();

        if (handler_->contains(absVLNV))
        {
            VLNV newAbsDefVLNV;

            if (!NewObjectDialog::saveAsDialog(this, handler_, absVLNV, newAbsDefVLNV, absDirectory,
                QStringLiteral("Set VLNV for abstraction definition")))
            {
                    return; // if user canceled
            }
            // save the created abstraction definition vlnv
            absVLNV = newAbsDefVLNV;
        }

        // Create a bus definition.
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef(new AL_IPXACTModels::BusDefinition());
        busDef->setVlnv(busVLNV);

        // Create the file for the bus definition.
        if (!handler_->writeModelToFile(absDirectory, busDef))
        {
    //        emit errorMessage(tr("Could not write model to %1").arg(absDirectory));
            return;
        }

        // create an abstraction definition
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef(new AL_IPXACTModels::AbstractionDefinition());
        absDef->setVlnv(absVLNV);

        // set reference from abstraction definition to bus definition
        absDef->setBusType(busVLNV);

        // create the file for the abstraction definition
        if (!handler_->writeModelToFile(absDirectory, absDef))
        {
    //        emit errorMessage(tr("Could not write model to %1").arg(absDirectory));
            return;
        }

        // Create interface with unique name within the component.
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
        QString ifName = busVLNV.getName();
        int id = 1;
        while(component_->hasInterface(ifName))
        {
            ifName = busVLNV.getName() + "_" + QString::number(id);
            id++;
        }

        busIf->setName(ifName);
        QSharedPointer<AL_IPXACTModels::AbstractionType> abstractionVLNV(new AL_IPXACTModels::AbstractionType());
        abstractionVLNV->setAbstractionRef(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
            new AL_IPXACTModels::ConfigurableVLNVReference(absVLNV)));
        busIf->getAbstractionTypes()->append(abstractionVLNV);
        busIf->setBusType(busVLNV);

        // Open the bus interface wizard.
        BusInterfaceWizard* wizard(new BusInterfaceWizard(component_, busIf, handler_, selectedPorts, this, absVLNV,
            dialog.getSignalSelection() == NewBusDialog::USE_DESCRIPTION));

        openBusInterfaceWizard(busIf, wizard);
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: PortsEditor::onCreateInterface()
    //-----------------------------------------------------------------------------
    void PortsEditor::onCreateInterface(QStringList const& selectedPorts)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
    
        // Open the bus interface wizard.
        auto wizard(new BusInterfaceWizard(component_, busIf, handler_, selectedPorts, this));

        openBusInterfaceWizard(busIf, wizard);
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::connectBusInterfaceWizard()
    //-----------------------------------------------------------------------------
    void PortsEditor::openBusInterfaceWizard(QSharedPointer<AL_IPXACTModels::BusInterface> busIf, BusInterfaceWizard* wizard)
    {
        component_->getBusInterfaces()->append(busIf);

        connect(wizard, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(wizard, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        if (wizard->exec() == QWizard::Accepted)
        {
            emit createInterface();
            // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
            emit signalContentChanged();
        }
        else
        {
            component_->getBusInterfaces()->removeAll(busIf);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: portseditor::changeExtensionsEditorItem()
    //-----------------------------------------------------------------------------
    void PortsEditor::changeExtensionsEditorItem(QModelIndex const& itemIndex)
    {
        QSharedPointer<AL_IPXACTModels::Extendable> extensionItem;
        QString extensionID;

        if (!itemIndex.isValid())
        {
            extensionItem = component_;
            extensionID = QLatin1String("Component: ") + component_->getVlnv().toString();
        }
        else
        {
            QSharedPointer<AL_IPXACTModels::Port> selectedPort;
            // Changed: 03.09.2026 — Compare against _WireTabPage (container under AWM), not wireEditor_.
            if (portTabs_->currentWidget() == _WireTabPage)
            {
                selectedPort = wireEditor_->getIndexedPort(itemIndex);
            }
            else
            {
                selectedPort = transactionalEditor_->getIndexedPort(itemIndex);
            }

            if (!selectedPort)
            {
                return;
            }

            extensionItem = selectedPort;
            extensionID = QLatin1String("Port: ") + selectedPort->name();
        }

        emit changeVendorExtensions(extensionID, extensionItem);
    }

    //-----
    // Function: PortsEditor::slotImportFromRtl()
    // Date: 09.09.2026
    // Opens MetroImportFromRtlDialog (same ImportEditor as Component Wizard) and applies the result.
    // Changed: 09.09.2026 — Use a session ComponentParameterFinder so ImportRunner does not
    // retarget the live Component Editor finder while the dialog is open.
    // Changed: 10.09.2026 — Metro Flat shell via MetroImportFromRtlDialog::Exec.
    //-----
    void PortsEditor::slotImportFromRtl()
    {
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> dialogParameterFinder(
            new AL_KactusAPI::ComponentParameterFinder(component_));
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> dialogExpressionFormatter(
            new AL_KactusAPI::ExpressionFormatter(dialogParameterFinder));

        QSharedPointer<AL_IPXACTModels::Component> importedComponent;
        if (!MetroImportFromRtlDialog::Exec(window(), component_, handler_, handler_,
                dialogParameterFinder, dialogExpressionFormatter, busInterface_, &importedComponent))
        {
            return;
        }

        if (!importedComponent)
        {
            return;
        }

        ApplyImportedComponent(importedComponent);
    }

    //-----
    // Function: PortsEditor::ApplyImportedComponent()
    // Date: 09.09.2026
    // Transfers ports/parameters/instantiations/views from ImportRunner snapshot into the live component.
    //-----
    void PortsEditor::ApplyImportedComponent(QSharedPointer<AL_IPXACTModels::Component> importedComponent)
    {
        component_->setPorts(importedComponent->getPorts());
        component_->setComponentInstantiations(importedComponent->getComponentInstantiations());
        component_->setViews(importedComponent->getViews());

        // Changed: 09.09.2026 — Mirror Document parameters mutated by VerilogParameterParser.
        component_->getParameters()->clear();
        for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *importedComponent->getParameters())
        {
            component_->getParameters()->append(parameter);
        }

        if (QSharedPointer<AL_KactusAPI::ComponentParameterFinder> componentParameterFinder =
            _ParameterFinder.dynamicCast<AL_KactusAPI::ComponentParameterFinder>())
        {
            componentParameterFinder->setComponent(component_);
        }

        setComponent(component_);
        refresh();
        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
    }

}; // end of 'namespace AL_UI'