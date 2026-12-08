#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentWizardViewsPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 09.10.2014
//
// Description:
// Component wizard page for setting up views.
//-----------------------------------------------------------------------------

#include "ComponentWizardViewsPage.h"
#include "ComponentWizardPages.h"
#include "ComponentWizard.h"
#include "ViewListModel.h"














#include <UI/Editor/ComponentEditor/views/ViewEditor.h>






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::ComponentWizardViewsPage()
    //-----------------------------------------------------------------------------
    ComponentWizardViewsPage::ComponentWizardViewsPage(AL_KactusAPI::LibraryInterface* lh,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        ComponentWizard* parent):
    QWizardPage(parent),
    library_(lh),
    parent_(parent),
    editorTabs_(new QTabWidget(this)),
    addButton_(new QPushButton(QIcon(":/resources/Res/add.png"), QString(), this)),
    removeButton_(new QPushButton(QIcon(":/resources/Res/remove.png"), QString(), this)),
    viewList_(new QListView(this)),
    viewModel_(new ViewListModel(this)),
    parameterFinder_(parameterFinder),
    expressionFormatter_(expressionFormatter),
    validator_(QSharedPointer<AL_KactusAPI::ExpressionParser>(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder)),
               parent_->getComponent()->getModel())
    {
        setTitle(tr("Views"));
        setSubTitle(tr("Setup the view(s) for the component.\n"
            "Views specify different representations of the component for e.g. simulation and synthesis."));
        setFinalPage(true);

        addButton_->setToolTip(tr("Add new view"));
        removeButton_->setToolTip(tr("Remove selection"));

        viewList_->setSelectionMode(QAbstractItemView::SingleSelection);
        viewList_->setModel(viewModel_);
    
        setupLayout();

        connect(addButton_, SIGNAL(clicked()), this, SLOT(onViewAdded()), Qt::UniqueConnection);
        connect(removeButton_, SIGNAL(clicked()), this, SLOT(onViewRemoved()), Qt::UniqueConnection);
        connect(viewList_, SIGNAL(clicked(QModelIndex const&)), 
            this, SLOT(onViewSelected(QModelIndex const&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::nextId()
    //-----------------------------------------------------------------------------
    int ComponentWizardViewsPage::nextId() const
    {
        return ComponentWizardPages::CONCLUSION;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::initializePage()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::initializePage()
    {   
       editorTabs_->clear();

       QSharedPointer<AL_IPXACTModels::Component> component = parent_->getComponent();
       viewModel_->setComponent(component);
   
       validator_.componentChange(component->getModel());

       foreach(QSharedPointer<AL_IPXACTModels::View> view, *component->getViews())
       {
           createEditorForView(component, view);
       }

       removeButton_->setEnabled(parent_->getComponent()->getViews()->count() > 1);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::isComplete()
    //-----------------------------------------------------------------------------
    bool ComponentWizardViewsPage::isComplete() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::onViewEdited()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::onViewEdited()
    {    
        int currentIndex = editorTabs_->currentIndex();

        editorTabs_->setTabText(currentIndex, parent_->getComponent()->getViewNames().at(currentIndex));
        updateIconForTab(currentIndex);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::onViewAdded()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::onViewAdded()
    {
        viewModel_->addView();

        QSharedPointer<AL_IPXACTModels::Component> component = parent_->getComponent(); 
        QSharedPointer<AL_IPXACTModels::View> createdView = component->getViews()->last();

        createEditorForView(component, createdView);

        removeButton_->setEnabled(true);

        emit completeChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::onViewRemoved()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::onViewRemoved()
    {
        QModelIndexList selectedIndexes = viewList_->selectionModel()->selectedIndexes();
        if (selectedIndexes.isEmpty())
        {
            return;
        }

        QModelIndex selectedIndex = selectedIndexes.first();
        QString selectedView = parent_->getComponent()->getViewNames().at(selectedIndex.row());    
    
        removeEditorsForView(selectedView);

        viewModel_->removeView(selectedIndex);

        removeButton_->setEnabled(parent_->getComponent()->getViews()->count() > 1);

        emit completeChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::onViewSelected()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::onViewSelected(QModelIndex const& index)
    {
        if (index.isValid())
        {
            editorTabs_->setCurrentIndex(index.row());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::createEditorForView()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::createEditorForView(QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::View> view)
    {
        QSharedPointer<AL_KactusAPI::ComponentInstantiationParameterFinder> instantiationParameterFinder(
            new AL_KactusAPI::ComponentInstantiationParameterFinder(QSharedPointer<AL_IPXACTModels::ComponentInstantiation>()));

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> combinedInstantiationFinder =
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder>(new AL_KactusAPI::MultipleParameterFinder);
        combinedInstantiationFinder->addFinder(parameterFinder_);
        combinedInstantiationFinder->addFinder(instantiationParameterFinder);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(
            new AL_KactusAPI::IPXactSystemVerilogParser(combinedInstantiationFinder));

        QSharedPointer<AL_KactusAPI::ExpressionFormatter> moduleFormatter(new AL_KactusAPI::ExpressionFormatter(combinedInstantiationFinder));

        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator(
            new AL_KactusAPI::Validator::ParameterValidator(expressionParser, component->getChoices()));
        AL_KactusAPI::ModuleParameterInterface* moduleParameterInterface = new AL_KactusAPI::ModuleParameterInterface(
            validator, expressionParser, moduleFormatter, instantiationParameterFinder);

        ViewEditor* editor = new ViewEditor(
            component, view, library_, combinedInstantiationFinder, moduleFormatter, moduleParameterInterface, this);
        int editorIndex = editorTabs_->addTab(editor, view->name());

        updateIconForTab(editorIndex);

        connect(editor, SIGNAL(contentChanged()), this, SLOT(onViewEdited()), Qt::UniqueConnection);
        connect(editor, SIGNAL(contentChanged()), this, SIGNAL(completeChanged()), Qt::UniqueConnection);    
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::updateIconForTab()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::updateIconForTab(int tabIndex) const
    {
        QSharedPointer<AL_IPXACTModels::View> viewInTab = parent_->getComponent()->getViews()->at(tabIndex);
        if (validator_.validate(viewInTab))
        {
            editorTabs_->setTabIcon(tabIndex, QIcon());
        }
        else
        {
            editorTabs_->setTabIcon(tabIndex, QIcon(":resources/Res/exclamation.png"));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::removeEditorsForView()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::removeEditorsForView(QString const& viewName)
    {
        for(int i = 0; i < editorTabs_->count(); i++)
        {
            if (editorTabs_->tabText(i) == viewName)
            {         
                QWidget* removedEditor = editorTabs_->widget(i);
                editorTabs_->removeTab(i);
                delete removedEditor;
                i--;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardViewsPage::setupLayout()
    //-----------------------------------------------------------------------------
    void ComponentWizardViewsPage::setupLayout()
    {
        viewList_->setMaximumHeight(75);
        editorTabs_->setContentsMargins(2, 2, 2, 2);

        QVBoxLayout* topLayout = new QVBoxLayout(this);

        QDialogButtonBox* viewListButtons = new QDialogButtonBox(Qt::Vertical, this);
        viewListButtons->addButton(addButton_, QDialogButtonBox::ActionRole);
        viewListButtons->addButton(removeButton_, QDialogButtonBox::ActionRole);
    
        QGroupBox* viewsBox = new QGroupBox(tr("Component views"), this);
        QHBoxLayout* viewsLayout = new QHBoxLayout(viewsBox);
        viewsLayout->addWidget(viewList_);
        viewsLayout->addWidget(viewListButtons);

        topLayout->addWidget(viewsBox);
        topLayout->addWidget(editorTabs_, 1);
    }

}; // end of 'namespace AL_UI'