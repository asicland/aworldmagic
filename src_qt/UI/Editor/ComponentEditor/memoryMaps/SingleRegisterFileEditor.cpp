#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: SingleRegisterFileEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Dan Chianucci
// Date: 19.06.2018
//
// Description:
// Editor for a single register file item in component editor tree.
//-----------------------------------------------------------------------------

#include "SingleRegisterFileEditor.h"



#include <UI/Editor/ComponentEditor/common/ExpressionEditor.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/AddressBlockEditor.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::SingleRegisterFileEditor()
    //-----------------------------------------------------------------------------
    SingleRegisterFileEditor::SingleRegisterFileEditor(AL_KactusAPI::RegisterInterface* registerInterface,
        QSharedPointer<AL_IPXACTModels::RegisterFile> registerFile, QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator,
        QWidget* parent):
    ItemEditor(component, handler, parent),
        registerFile_(registerFile),
        nameEditor_(registerFile, this, tr("Register file name and description")),
        registersEditor_(new AddressBlockEditor(
            registerFile->getRegisterData(), registerInterface, component, handler, parameterFinder, this)),
        registerFileEditor_(new RegisterFileEditor(registerFile_->getRegisterData(), component, handler,
            parameterFinder, expressionFormatter, registerFileValidator, this)),
        offsetEditor_(new ExpressionEditor(parameterFinder, this)),
        rangeEditor_(new ExpressionEditor(parameterFinder, this)),
        dimensionEditor_(new ExpressionEditor(parameterFinder, this)),
        isPresentEditor_(new ExpressionEditor(parameterFinder, this)),
        expressionParser_(expressionParser),
        registerFileValidator_(registerFileValidator)
    {
        offsetEditor_->setFixedHeight(20);
        rangeEditor_->setFixedHeight(20);
        dimensionEditor_->setFixedHeight(20);
        isPresentEditor_->setFixedHeight(20);

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
        componentParametersModel->setExpressionParser(expressionParser_);

        ParameterCompleter* offsetParameterCompleter = new ParameterCompleter(this);
        offsetParameterCompleter->setModel(componentParametersModel);

        ParameterCompleter* rangeParameterCompleter = new ParameterCompleter(this);
        rangeParameterCompleter->setModel(componentParametersModel);

        ParameterCompleter* dimensionParameterCompleter = new ParameterCompleter(this);
        dimensionParameterCompleter->setModel(componentParametersModel);

        ParameterCompleter* isPresentCompleter = new ParameterCompleter(this);
        isPresentCompleter->setModel(componentParametersModel);

        offsetEditor_->setAppendingCompleter(offsetParameterCompleter);
        rangeEditor_->setAppendingCompleter(rangeParameterCompleter);
        dimensionEditor_->setAppendingCompleter(dimensionParameterCompleter);
        isPresentEditor_->setAppendingCompleter(isPresentCompleter);

        setupLayout();

        connectSignals();

        offsetEditor_->setProperty("mandatoryField", true);
        rangeEditor_->setProperty("mandatoryField", true);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::showEvent()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::showEvent(QShowEvent* event)
    {
        QWidget::showEvent(event);
        emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/addressblock.html");
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::refresh()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::refresh()
    {
        nameEditor_.refresh();
        registerFileEditor_->refresh();

        registersEditor_->refresh();
        registerFileEditor_->refresh();

        changeExpressionEditorsSignalBlockStatus(true);

        offsetEditor_->setExpression(registerFile_->getAddressOffset());
        offsetEditor_->setToolTip(formattedValueFor(registerFile_->getAddressOffset()));

        rangeEditor_->setExpression(registerFile_->getRange());
        rangeEditor_->setToolTip(formattedValueFor(registerFile_->getRange()));

        dimensionEditor_->setExpression(registerFile_->getDimension());
        dimensionEditor_->setToolTip(formattedValueFor(registerFile_->getDimension()));

        isPresentEditor_->setExpression(registerFile_->getIsPresent());
        isPresentEditor_->setToolTip(formattedValueFor(registerFile_->getIsPresent()));

        changeExpressionEditorsSignalBlockStatus(false);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::onRangeChanged()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::onRangeEdited()
    {
        rangeEditor_->finishEditingCurrentWord();
        registerFile_->setRange(rangeEditor_->getExpression());

        rangeEditor_->setToolTip(formattedValueFor(registerFile_->getRange()));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::onDimensionEdited()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::onDimensionEdited()
    {
        dimensionEditor_->finishEditingCurrentWord();

        QString newDimension = dimensionEditor_->getExpression();
        registerFile_->setDimension(newDimension);

        dimensionEditor_->setToolTip(formattedValueFor(newDimension));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::onOffsetEdited()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::onOffsetEdited()
    {
        offsetEditor_->finishEditingCurrentWord();
        registerFile_->setAddressOffset(offsetEditor_->getExpression());

        QString formattedAddressOffset = formattedValueFor(registerFile_->getAddressOffset());
        offsetEditor_->setToolTip(formattedAddressOffset);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterEditor::onIsPresentEdited()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::onIsPresentEdited()
    {
        isPresentEditor_->finishEditingCurrentWord();

        QString newIsPresent = isPresentEditor_->getExpression();
        registerFile_->setIsPresent(newIsPresent);

        isPresentEditor_->setToolTip(formattedValueFor(newIsPresent));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::formattedValueFor()
    //-----------------------------------------------------------------------------
    QString SingleRegisterFileEditor::formattedValueFor(QString const& expression) const
    {
        return AL_KactusAPI::ExpressionFormatter::format(expression, expressionParser_);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::setupLayout()
    {
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);

        QHBoxLayout* scrollLayout = new QHBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        QGroupBox* registerDefinitionGroup = new QGroupBox(tr("Register file definition"));

        QFormLayout* registerDefinitionLayout = new QFormLayout(registerDefinitionGroup);
        registerDefinitionLayout->addRow(tr("Offset [AUB], f(x):"), offsetEditor_);
        registerDefinitionLayout->addRow(tr("Range [AUB], f(x):"), rangeEditor_);
        registerDefinitionLayout->addRow(tr("Dimension, f(x):"), dimensionEditor_);
        registerDefinitionLayout->addRow(tr("Is present, f(x):"), isPresentEditor_);

        QHBoxLayout* topOfPageLayout = new QHBoxLayout();
        topOfPageLayout->addWidget(&nameEditor_, 0);
        topOfPageLayout->addWidget(registerDefinitionGroup, 0);

        QWidget* topOfPageWidget = new QWidget();
        topOfPageWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        topOfPageWidget->setLayout(topOfPageLayout);
        topOfPageWidget->setContentsMargins(0, 0, 0, 0);

        QSplitter* verticalSplitter = new QSplitter(Qt::Vertical, scrollArea);
        verticalSplitter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        verticalSplitter->addWidget(topOfPageWidget);
        verticalSplitter->addWidget(registersEditor_);
        verticalSplitter->addWidget(registerFileEditor_);
        verticalSplitter->setStretchFactor(0, 1);
        verticalSplitter->setStretchFactor(1, 2);
        verticalSplitter->setStretchFactor(2, 2);

        for (int i = 1; i < 3; ++i)
        {
            QSplitterHandle* handle = verticalSplitter->handle(i);
            QVBoxLayout* handleLayout = new QVBoxLayout(handle);
            handleLayout->setSpacing(0);
            handleLayout->setContentsMargins(0, 0, 0, 0);

            QFrame* line = new QFrame(handle);
            line->setLineWidth(2);
            line->setMidLineWidth(2);
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            handleLayout->addWidget(line);
        }

        verticalSplitter->setHandleWidth(10);

        scrollArea->setWidget(verticalSplitter);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::connectSignals()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::connectSignals()
    {
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registersEditor_, &AddressBlockEditor::childAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registersEditor_, &AddressBlockEditor::childRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(increaseReferences(QString const&)),
            this, SIGNAL(increaseReferences(QString const&)), Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(decreaseReferences(QString const&)),
            this, SIGNAL(decreaseReferences(QString const&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registerFileEditor_, &RegisterFileEditor::childAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registerFileEditor_, &RegisterFileEditor::childRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);
        connect(registerFileEditor_, SIGNAL(increaseReferences(QString const&)),
            this, SIGNAL(increaseReferences(QString const&)), Qt::UniqueConnection);
        connect(registerFileEditor_, SIGNAL(decreaseReferences(QString const&)),
            this, SIGNAL(decreaseReferences(QString const&)), Qt::UniqueConnection);

        connect(offsetEditor_, SIGNAL(increaseReference(QString const&)),
            this, SIGNAL(increaseReferences(QString const&)), Qt::UniqueConnection);
        connect(offsetEditor_, SIGNAL(decreaseReference(QString const&)),
            this, SIGNAL(decreaseReferences(QString const&)), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(increaseReference(QString const&)),
            this, SIGNAL(increaseReferences(QString const&)), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(decreaseReference(QString const&)),
            this, SIGNAL(decreaseReferences(QString const&)), Qt::UniqueConnection);
        connect(dimensionEditor_, SIGNAL(increaseReference(QString const&)),
            this, SIGNAL(increaseReferences(QString const&)), Qt::UniqueConnection);
        connect(dimensionEditor_, SIGNAL(decreaseReference(QString const&)),
            this, SIGNAL(decreaseReferences(QString const&)), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(increaseReference(QString const&)),
            this, SIGNAL(increaseReferences(QString const&)), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(decreaseReference(QString const&)),
            this, SIGNAL(decreaseReferences(QString const&)), Qt::UniqueConnection);

        connect(offsetEditor_, SIGNAL(editingFinished()), this, SLOT(onOffsetEdited()), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(editingFinished()), this, SLOT(onRangeEdited()), Qt::UniqueConnection);
        connect(dimensionEditor_, SIGNAL(editingFinished()), this, SLOT(onDimensionEdited()), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(editingFinished()), this, SLOT(onIsPresentEdited()), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&nameEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(offsetEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(rangeEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(dimensionEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(isPresentEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registersEditor_, &AddressBlockEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registerFileEditor_, &RegisterFileEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        connect(&nameEditor_, SIGNAL(nameChanged()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(offsetEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(dimensionEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(graphicsChanged(int)), this, SIGNAL(childGraphicsChanged(int)), Qt::UniqueConnection);
        connect(registerFileEditor_, SIGNAL(graphicsChanged(int)), this, SIGNAL(childGraphicsChanged(int)), Qt::UniqueConnection);

        connect(offsetEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);
        connect(dimensionEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);
        
        connect(registersEditor_, SIGNAL(childAddressingChanged(int)),
            this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);
        connect(registerFileEditor_, SIGNAL(childAddressingChanged(int)),
            this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);

        connect(registersEditor_, SIGNAL(registerNameChanged(QString const&, QString const&)),
            this, SIGNAL(registerNameChanged(QString const&, QString const&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterFileEditor::changeExpressionEditorSignalBlocks()
    //-----------------------------------------------------------------------------
    void SingleRegisterFileEditor::changeExpressionEditorsSignalBlockStatus(bool blockStatus) const
    {
        offsetEditor_->blockSignals(blockStatus);
        rangeEditor_->blockSignals(blockStatus);
        dimensionEditor_->blockSignals(blockStatus);
        isPresentEditor_->blockSignals(blockStatus);
    }

}; // end of 'namespace AL_UI'
