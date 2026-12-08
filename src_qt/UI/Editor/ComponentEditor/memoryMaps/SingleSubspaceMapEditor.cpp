#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: SingleSubspaceMapEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 24.02.2022
//
// Description:
// Editor for editing the details of a single subspace map.
//-----------------------------------------------------------------------------

#include "SingleSubspaceMapEditor.h"











#include <UI/Widgets/busReferenceComboBox/BusReferenceComboBox.h>
#include <UI/Widgets/segmentComboBox/SegmentComboBox.h>

#include <UI/Editor/ComponentEditor/common/ExpressionEditor.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>

#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::SingleSubspaceMapEditor()
    //-----------------------------------------------------------------------------
    SingleSubspaceMapEditor::SingleSubspaceMapEditor(AL_KactusAPI::SubspaceMapInterface* subspaceInterface,
        QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspaceMap, QSharedPointer<AL_IPXACTModels::MemoryMapBase> containingMap,
        QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QWidget* parent /* = 0 */):
    ItemEditor(component, handler, parent),
        nameEditor_(subspaceMap, this, tr("Subspace map name and description")),
        baseAddressEditor_(new ExpressionEditor(parameterFinder, this)),
        isPresentEditor_(new ExpressionEditor(parameterFinder, this)),
        masterSelector_(),
        segmentSelector_(),
        subspaceName_(subspaceMap->name().toStdString()),
        subspaceInterface_(subspaceInterface),
        containingMap_(containingMap),
        expressionParser_(expressionParser)
    {
        subspaceInterface_->setMemoryBlocks(containingMap_->getMemoryBlocks());
        subspaceInterface_->setupSubInterfaces(component);

        constructComboBoxes();

        baseAddressEditor_->setFixedHeight(20);
        isPresentEditor_->setFixedHeight(20);

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
        componentParametersModel->setExpressionParser(expressionParser_);

        ParameterCompleter* baseAddressEditorCompleter = new ParameterCompleter(this);
        baseAddressEditorCompleter->setModel(componentParametersModel);
        
        ParameterCompleter* isPresentEditorCompleter = new ParameterCompleter(this);
        isPresentEditorCompleter->setModel(componentParametersModel);

        baseAddressEditor_->setAppendingCompleter(baseAddressEditorCompleter);
        isPresentEditor_->setAppendingCompleter(isPresentEditorCompleter);

        setupLayout();

        connectSignals();

        baseAddressEditor_->setProperty("mandatoryField", true);
        masterSelector_->setProperty("mandatoryField", true);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::constructComboBoxes()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::constructComboBoxes()
    {
        QString masterReference = QString::fromStdString(subspaceInterface_->getMasterReference(subspaceName_));

        masterSelector_ = new BusReferenceComboBox(subspaceInterface_->getBusInterface(), this);
        masterSelector_->setupSelection(masterReference, General::MASTER);

        segmentSelector_ = new SegmentComboBox(this);

        QSharedPointer<AL_IPXACTModels::AddressSpace> space = getSpace(masterReference);
        if (space)
        {
            QString segmentReference = QString::fromStdString(subspaceInterface_->getSegmentReference(subspaceName_));
            segmentSelector_->setupSelection(space, masterReference);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::getSpace()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AddressSpace> SingleSubspaceMapEditor::getSpace(QString const& busReference)
    {
        AL_KactusAPI::BusInterfaceInterface* busInterface = subspaceInterface_->getBusInterface();

        QString spaceReference =
            QString::fromStdString(busInterface->getAddressSpaceReference(busReference.toStdString()));
        if (!spaceReference.isEmpty())
        {
            for (auto space : *component()->getAddressSpaces())
            {
                if (space->name() == spaceReference)
                {
                    return space;
                }
            }
        }

        return QSharedPointer<AL_IPXACTModels::AddressSpace>();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::showEvent()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::showEvent(QShowEvent* event)
    {
        QWidget::showEvent(event);
        emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/subspacemap.html");
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::refresh()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::refresh()
    {
        subspaceInterface_->setMemoryBlocks(containingMap_->getMemoryBlocks());
        subspaceInterface_->setupSubInterfaces(component());

        nameEditor_.refresh();

        changeExpressionEditorSignalBlockStatus(true);

        baseAddressEditor_->setExpression(
            QString::fromStdString(subspaceInterface_->getBaseAddressExpression(subspaceName_)));
        baseAddressEditor_->setToolTip(
            QString::fromStdString(subspaceInterface_->getBaseAddressValue(subspaceName_)));

        isPresentEditor_->setExpression(
            QString::fromStdString(subspaceInterface_->getIsPresentExpression(subspaceName_)));
        isPresentEditor_->setToolTip(QString::fromStdString(subspaceInterface_->getIsPresentValue(subspaceName_)));

        changeExpressionEditorSignalBlockStatus(false);

        QString busReference = QString::fromStdString(subspaceInterface_->getMasterReference(subspaceName_));
        QString segmentReference = QString::fromStdString(subspaceInterface_->getSegmentReference(subspaceName_));
        QSharedPointer<AL_IPXACTModels::AddressSpace> space = getSpace(busReference);

        masterSelector_->setupSelection(busReference, General::MASTER);
        segmentSelector_->setupSelection(space, segmentReference);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::onBaseAddressChanged()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::onBaseAddressChanged()
    {
        baseAddressEditor_->finishEditingCurrentWord();

        subspaceInterface_->setBaseAddress(subspaceName_, baseAddressEditor_->getExpression().toStdString());
        baseAddressEditor_->setToolTip(QString::fromStdString(subspaceInterface_->getBaseAddressValue(subspaceName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::onIsPresentEdited()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::onIsPresentEdited()
    {
        isPresentEditor_->finishEditingCurrentWord();

        subspaceInterface_->setIsPresent(subspaceName_, isPresentEditor_->getExpression().toStdString());
        isPresentEditor_->setToolTip(QString::fromStdString(subspaceInterface_->getIsPresentValue(subspaceName_)));

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
        emit graphicsChanged();
        emit addressingChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::setupLayout()
    {
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);

        QHBoxLayout* scrollLayout = new QHBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        QGroupBox* subspaceDefinitionGroup = new QGroupBox(tr("Subspace map definition"));
        QFormLayout* subspaceDefinitionLayout = new QFormLayout(subspaceDefinitionGroup);

        subspaceDefinitionLayout->addRow(tr("Base Address [AUB], f(x):"), baseAddressEditor_);
        
        subspaceDefinitionLayout->addRow(tr("Master bus interface reference:"), masterSelector_);
        subspaceDefinitionLayout->addRow(tr("Segment reference:"), segmentSelector_);
        subspaceDefinitionLayout->addRow(tr("Is present, f(x):"), isPresentEditor_);

        QGridLayout* topOfPageLayout = new QGridLayout();
        topOfPageLayout->addWidget(&nameEditor_, 0, 0, 1, 1);
        topOfPageLayout->addWidget(subspaceDefinitionGroup, 0, 1, 1, 1);    
        topOfPageLayout->setRowStretch(1, 1);

        QWidget* topOfPageWidget = new QWidget(scrollArea);
        topOfPageWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        topOfPageWidget->setLayout(topOfPageLayout);
        topOfPageWidget->setContentsMargins(0, 0, 0, 0);

        scrollArea->setWidget(topOfPageWidget);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::connectSignals()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::connectSignals() const
    {
        connect(masterSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onMasterSelected(QString const&)), Qt::UniqueConnection);
        connect(segmentSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onSegmentSelected(QString const&)), Qt::UniqueConnection);

        connect(baseAddressEditor_, SIGNAL(increaseReference(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(baseAddressEditor_, SIGNAL(decreaseReference(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(increaseReference(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(decreaseReference(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(baseAddressEditor_, SIGNAL(editingFinished()), this, SLOT(onBaseAddressChanged()), Qt::UniqueConnection);    

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&nameEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(baseAddressEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        connect(&nameEditor_, SIGNAL(nameChanged()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);

        connect(baseAddressEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(baseAddressEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);

        connect(isPresentEditor_, SIGNAL(editingFinished()), this, SLOT(onIsPresentEdited()), Qt::UniqueConnection);

        connect(&nameEditor_, SIGNAL(nameChanged()), this, SLOT(onSubspaceNameChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::changeExpressionEditorSignalBlocks()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::changeExpressionEditorSignalBlockStatus(bool blockStatus)
    {
        baseAddressEditor_->blockSignals(blockStatus);
        isPresentEditor_->blockSignals(blockStatus);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::onSubspaceNameChanged()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::onSubspaceNameChanged(QString const& oldName, QString const& newName)
    {
        if (oldName == QString::fromStdString(subspaceName_))
        {
            subspaceName_ = newName.toStdString();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::onSubspaceNameChanged()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::onSubspaceNameChanged()
    {
        QString oldName = QString::fromStdString(subspaceName_);
        subspaceName_ = nameEditor_.name().toStdString();

        emit thisEditorNameChange(oldName, QString::fromStdString(subspaceName_));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::onMasterSelected()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::onMasterSelected(QString const& newMasterReference)
    {
        subspaceInterface_->setMasterReference(subspaceName_, newMasterReference.toStdString());

        QSharedPointer<AL_IPXACTModels::AddressSpace> space = getSpace(newMasterReference);
        if (space)
        {
            QString segmentReference = QString::fromStdString(subspaceInterface_->getSegmentReference(subspaceName_));
            segmentSelector_->setupSelection(space, segmentReference);
        }

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
        emit graphicsChanged();
        emit addressingChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleSubspaceMapEditor::onSegmentSelected()
    //-----------------------------------------------------------------------------
    void SingleSubspaceMapEditor::onSegmentSelected(QString const& newSegment)
    {
        subspaceInterface_->setSegmentReference(subspaceName_, newSegment.toStdString());

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
        emit graphicsChanged();
        emit addressingChanged();
    }

}; // end of 'namespace AL_UI'
