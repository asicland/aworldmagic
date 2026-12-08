#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: SingleAddressBlockEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.04.2015
//
// Description:
// Editor for editing the details of a single address block.
//-----------------------------------------------------------------------------

#include "SingleAddressBlockEditor.h"

#include "RegisterFileEditor.h"









#include <UI/Widgets/usageComboBox/UsageComboBox.h>
#include <UI/Widgets/accessComboBox/AccessComboBox.h>
#include <UI/Widgets/booleanComboBox/BooleanComboBox.h>

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/common/ExpressionEditor.h>

#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::SingleAddressBlockEditor()
    //-----------------------------------------------------------------------------
    SingleAddressBlockEditor::SingleAddressBlockEditor(AL_KactusAPI::AddressBlockInterface* blockInterface,
        QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock,
        QSharedPointer<AL_IPXACTModels::MemoryMapBase> containingMap,
        QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::Validator::AddressBlockValidator> addressBlockValidator,
        QWidget* parent):
    ItemEditor(component, handler, parent),
        nameEditor_(addressBlock, this, tr("Address block name and description")),
        usageEditor_(),
        baseAddressEditor_(new ExpressionEditor(parameterFinder, this)),
        rangeEditor_(new ExpressionEditor(parameterFinder, this)),
        widthEditor_(new ExpressionEditor(parameterFinder, this)),
        isPresentEditor_(new ExpressionEditor(parameterFinder, this)),
        accessEditor_(),
        volatileEditor_(),
        registersEditor_(new AddressBlockEditor(addressBlock->getRegisterData(), blockInterface->getSubInterface(),
            component, handler, parameterFinder, this)),
        registerFilesEditor_(new RegisterFileEditor(addressBlock->getRegisterData(), component, handler,
            parameterFinder, expressionFormatter, addressBlockValidator->getRegisterFileValidator(), this)),
        blockName_(addressBlock->name().toStdString()),
        blockInterface_(blockInterface),
        containingMap_(containingMap),
        expressionParser_(expressionParser)
    {
        blockInterface_->setMemoryBlocks(containingMap_->getMemoryBlocks());

        baseAddressEditor_->setFixedHeight(20);
        rangeEditor_->setFixedHeight(20);
        widthEditor_->setFixedHeight(20);
        isPresentEditor_->setFixedHeight(20);

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
        componentParametersModel->setExpressionParser(expressionParser_);

        ParameterCompleter* baseAddressEditorCompleter = new ParameterCompleter(this);
        baseAddressEditorCompleter->setModel(componentParametersModel);

        ParameterCompleter* rangeEditorCompleter = new ParameterCompleter(this);
        rangeEditorCompleter->setModel(componentParametersModel);

        ParameterCompleter* widthEditorCompleter = new ParameterCompleter(this);
        widthEditorCompleter->setModel(componentParametersModel);
        
        ParameterCompleter* isPresentEditorCompleter = new ParameterCompleter(this);
        isPresentEditorCompleter->setModel(componentParametersModel);

        baseAddressEditor_->setAppendingCompleter(baseAddressEditorCompleter);
        rangeEditor_->setAppendingCompleter(rangeEditorCompleter);
        widthEditor_->setAppendingCompleter(widthEditorCompleter);
        isPresentEditor_->setAppendingCompleter(isPresentEditorCompleter);

        setupLayout();

        connectSignals();

        baseAddressEditor_->setProperty("mandatoryField", true);
        rangeEditor_->setProperty("mandatoryField", true);
        widthEditor_->setProperty("mandatoryField", true);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::showEvent()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::showEvent(QShowEvent* event)
    {
        QWidget::showEvent(event);
        emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/addressblock.html");
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::refresh()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::refresh()
    {
        blockInterface_->setMemoryBlocks(containingMap_->getMemoryBlocks());

        nameEditor_.refresh();
        registersEditor_->refresh();

        General::Usage usage = blockInterface_->getUsage(blockName_);
        registersEditor_->setEnabled(blockInterface_->hasRegisters(blockName_) || (usage != General::RESERVED));
        registerFilesEditor_->setEnabled(blockInterface_->hasRegisters(blockName_) || (usage != General::RESERVED));

        usageEditor_->setCurrentValue(usage);

        changeExpressionEditorSignalBlockStatus(true);

        baseAddressEditor_->setExpression(
            QString::fromStdString(blockInterface_->getBaseAddressExpression(blockName_)));
        baseAddressEditor_->setToolTip(
            QString::fromStdString(blockInterface_->getBaseAddressValue(blockName_)));

        rangeEditor_->setExpression(QString::fromStdString(blockInterface_->getRangeExpression(blockName_)));
        rangeEditor_->setToolTip(QString::fromStdString(blockInterface_->getRangeValue(blockName_)));

        widthEditor_->setExpression(QString::fromStdString(blockInterface_->getWidthExpression(blockName_)));
        widthEditor_->setToolTip(QString::fromStdString(blockInterface_->getWidthValue(blockName_)));

        isPresentEditor_->setExpression(QString::fromStdString(blockInterface_->getIsPresentExpression(blockName_)));
        isPresentEditor_->setToolTip(QString::fromStdString(blockInterface_->getIsPresentValue(blockName_)));

        changeExpressionEditorSignalBlockStatus(false);

        accessEditor_->setCurrentValue(blockInterface_->getAccess(blockName_));
        volatileEditor_->setCurrentValue(QString::fromStdString(blockInterface_->getVolatile(blockName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onBaseAddressChanged()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onBaseAddressChanged()
    {
        baseAddressEditor_->finishEditingCurrentWord();

        blockInterface_->setBaseAddress(blockName_, baseAddressEditor_->getExpression().toStdString());
        baseAddressEditor_->setToolTip(QString::fromStdString(blockInterface_->getBaseAddressValue(blockName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onRangeChanged()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onRangeChanged()
    {
        rangeEditor_->finishEditingCurrentWord();

        blockInterface_->setRange(blockName_, rangeEditor_->getExpression().toStdString());
        rangeEditor_->setToolTip(QString::fromStdString(blockInterface_->getRangeValue(blockName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onWidthChanged()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onWidthChanged()
    {
        widthEditor_->finishEditingCurrentWord();

        blockInterface_->setWidth(blockName_, widthEditor_->getExpression().toStdString());
        widthEditor_->setToolTip(QString::fromStdString(blockInterface_->getWidthValue(blockName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleRegisterEditor::onIsPresentEdited()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onIsPresentEdited()
    {
        isPresentEditor_->finishEditingCurrentWord();

        blockInterface_->setIsPresent(blockName_, isPresentEditor_->getExpression().toStdString());
        isPresentEditor_->setToolTip(
            QString::fromStdString(blockInterface_->getIsPresentValue(blockName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::formattedValueFor()
    //-----------------------------------------------------------------------------
    QString SingleAddressBlockEditor::formattedValueFor(QString const& expression) const
    {
        return AL_KactusAPI::ExpressionFormatter::format(expression, expressionParser_);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onUsageSelected()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onUsageSelected(QString const& newUsage)
    {
        General::Usage usage = General::str2Usage(newUsage, General::USAGE_COUNT);

        blockInterface_->setUsage(blockName_, newUsage.toStdString());
        registersEditor_->setEnabled(blockInterface_->hasRegisters(blockName_) || (usage != General::RESERVED));
        registerFilesEditor_->setEnabled(blockInterface_->hasRegisters(blockName_) || (usage != General::RESERVED));

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onAccessSelected()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onAccessSelected(QString const& newAccess)
    {
        blockInterface_->setAccess(blockName_, newAccess.toStdString());

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onVolatileSelected()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onVolatileSelected(QString const& newVolatileValue)
    {
        blockInterface_->setVolatile(blockName_, newVolatileValue.toStdString());

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::setupLayout()
    {
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);

        QHBoxLayout* scrollLayout = new QHBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        QGroupBox* addressBlockDefinitionGroup = new QGroupBox(tr("Address block definition"));

        QFormLayout* addressBlockDefinitionLayout = new QFormLayout(addressBlockDefinitionGroup);

        addressBlockDefinitionLayout->addRow(tr("Base Address [AUB], f(x):"), baseAddressEditor_);
        addressBlockDefinitionLayout->addRow(tr("Range [AUB], f(x):"), rangeEditor_);
        addressBlockDefinitionLayout->addRow(tr("Width [bits], f(x):"), widthEditor_);
        addressBlockDefinitionLayout->addRow(tr("Is present, f(x):"), isPresentEditor_);

        usageEditor_ = new UsageComboBox(addressBlockDefinitionGroup);
        addressBlockDefinitionLayout->addRow(tr("Usage:"), usageEditor_);

        accessEditor_ = new AccessComboBox(addressBlockDefinitionGroup);
        addressBlockDefinitionLayout->addRow(tr("Access:"), accessEditor_);
        volatileEditor_ = new BooleanComboBox(addressBlockDefinitionGroup);
        addressBlockDefinitionLayout->addRow(tr("Volatile:"), volatileEditor_);

        connect(usageEditor_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onUsageSelected(QString const&)), Qt::UniqueConnection);

        connect(accessEditor_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onAccessSelected(QString const&)), Qt::UniqueConnection);

        connect(volatileEditor_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onVolatileSelected(QString const&)), Qt::UniqueConnection);

        QHBoxLayout* topOfPageLayout = new QHBoxLayout();
        topOfPageLayout->addWidget(&nameEditor_, 0);
        topOfPageLayout->addWidget(addressBlockDefinitionGroup, 0);

        QWidget* topOfPageWidget = new QWidget();
        topOfPageWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        topOfPageWidget->setLayout(topOfPageLayout);
        topOfPageWidget->setContentsMargins(0, 0, 0, 0);

        QSplitter* verticalSplitter = new QSplitter(Qt::Vertical, scrollArea);
        verticalSplitter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        verticalSplitter->addWidget(topOfPageWidget);
        verticalSplitter->addWidget(registersEditor_);
        verticalSplitter->addWidget(registerFilesEditor_);
        verticalSplitter->setStretchFactor(0, 1);
        verticalSplitter->setStretchFactor(1, 2);
        verticalSplitter->setStretchFactor(2, 2);

        for (int i = 1; i <= 2; ++i)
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
    // Function: SingleAddressBlockEditor::connectSignals()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::connectSignals() const
    {
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registersEditor_, &AddressBlockEditor::childAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registersEditor_, &AddressBlockEditor::childRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(registersEditor_, SIGNAL(registerNameChanged(QString const&, QString const&)),
            this, SIGNAL(registerNameChanged(QString const&, QString const&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registerFilesEditor_, &RegisterFileEditor::childAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registerFilesEditor_, &RegisterFileEditor::childRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);
        connect(registerFilesEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(registerFilesEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(baseAddressEditor_, SIGNAL(increaseReference(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(baseAddressEditor_, SIGNAL(decreaseReference(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(increaseReference(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(decreaseReference(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(widthEditor_, SIGNAL(increaseReference(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(widthEditor_, SIGNAL(decreaseReference(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(increaseReference(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(decreaseReference(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(baseAddressEditor_, SIGNAL(editingFinished()), this, SLOT(onBaseAddressChanged()), Qt::UniqueConnection);    
        connect(rangeEditor_, SIGNAL(editingFinished()), this, SLOT(onRangeChanged()), Qt::UniqueConnection);
        connect(widthEditor_, SIGNAL(editingFinished()), this, SLOT(onWidthChanged()), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&nameEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registersEditor_, &AddressBlockEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(registerFilesEditor_, &RegisterFileEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(baseAddressEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(rangeEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(widthEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        connect(&nameEditor_, SIGNAL(nameChanged()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(graphicsChanged(int)), this, SIGNAL(childGraphicsChanged(int)), Qt::UniqueConnection);
        connect(registersEditor_, SIGNAL(childAddressingChanged(int)), this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);    

        connect(registerFilesEditor_, SIGNAL(graphicsChanged(int)), this, SIGNAL(childGraphicsChanged(int)), Qt::UniqueConnection);
        connect(registerFilesEditor_, SIGNAL(childAddressingChanged(int)), this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);

        connect(baseAddressEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(baseAddressEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);
        
        connect(rangeEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(rangeEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);

        connect(widthEditor_, SIGNAL(editingFinished()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
        connect(widthEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);

        connect(isPresentEditor_, SIGNAL(editingFinished()), this, SLOT(onIsPresentEdited()), Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(isPresentEditor_, &ExpressionEditor::editingFinished, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(isPresentEditor_, SIGNAL(editingFinished()), this, SIGNAL(addressingChanged()), Qt::UniqueConnection);

        connect(&nameEditor_, SIGNAL(nameChanged()), this, SLOT(onAddressBlockNameChanged()), Qt::UniqueConnection);

        connect(this, SIGNAL(addressUnitBitsChanged(int)),
            registersEditor_, SIGNAL(addressUnitBitsChanged(int)), Qt::UniqueConnection);
        connect(this, SIGNAL(addressUnitBitsChanged(int)),
            registerFilesEditor_, SIGNAL(addressUnitBitsChanged(int)), Qt::UniqueConnection);
        connect(registerFilesEditor_, SIGNAL(childAddressingChanged(int)), this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::changeExpressionEditorSignalBlocks()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::changeExpressionEditorSignalBlockStatus(bool blockStatus)
    {
        baseAddressEditor_->blockSignals(blockStatus);
        rangeEditor_->blockSignals(blockStatus);
        widthEditor_->blockSignals(blockStatus);
        isPresentEditor_->blockSignals(blockStatus);
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onAddressBlockNameChanged()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onAddressBlockNameChanged(QString const& oldName, QString const& newName)
    {
        if (oldName == QString::fromStdString(blockName_))
        {
            blockName_ = newName.toStdString();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SingleAddressBlockEditor::onAddressBlockNameChanged()
    //-----------------------------------------------------------------------------
    void SingleAddressBlockEditor::onAddressBlockNameChanged()
    {
        blockName_ = nameEditor_.name().toStdString();
    }

}; // end of 'namespace AL_UI'
