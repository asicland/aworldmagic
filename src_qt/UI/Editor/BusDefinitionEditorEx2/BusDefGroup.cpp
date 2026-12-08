#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusDefGroup.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// BusDefGroup contains elements to set the properties of a Bus Definition.
//-----------------------------------------------------------------------------

#include "BusDefGroup.h"

#include <UI/Widgets/vlnvDisplayer/VLNVDisplayer.h>
#include <UI/Widgets/vlnvEditor/VLNVEditor.h>

#include <KactusAPI/utilities/BusDefinitionUtils.h>

namespace
{

//-----
// Function: SetCheckedWithoutSignals()
// Date: 04.11.2026
// Set a constraint checkbox without toggled, and restore the previous block.
//-----
void SetCheckedWithoutSignals(QCheckBox& checkBox, bool checked)
{
    const bool wasBlocked = checkBox.blockSignals(true);
    checkBox.setChecked(checked);
    checkBox.blockSignals(wasBlocked);
}

}

namespace AL_UI_BUSDEF_EDITOR
{

// Changed: 19.10.2026 — Show the joined VLNV row so the whole VLNV can be copied.
//-----
// Function: BusDefGroup::BusDefGroup()
// Date: 04.09.2026
// Port of AWM BusDefGroup; VLNVDisplayer replaces missing DocumentNameGroupEditor.
//-----
BusDefGroup::BusDefGroup(AL_KactusAPI::LibraryInterface* libraryHandler, QWidget* parent):
QWidget(parent),
library_(libraryHandler),
busDef_(),
directConnection_(tr("Allow direct connections"), this),
isBroadcast_(tr("Support broadcast"), this),
isAddressable_(tr("Addressable bus"), this),
maxMastersEditor_(this),
maxSlavesEditor_(this),
systemGroupEditor_(libraryHandler, this),
descriptionEditor_(this),
vlnvDisplay_(new AL_UI::VLNVDisplayer(this, VLNV())),
extendEditor_(new AL_UI::VLNVEditor(VLNV::BUSDEFINITION, libraryHandler, parent, this))
{
    vlnvDisplay_->setTitle(QStringLiteral("Bus definition"));
    // Changed: 19.10.2026 — Show vendor|library|name|version under Version so Bus
    // definition can copy it with Ctrl+C, matching Component Summary.
    vlnvDisplay_->setJoinedVlnvVisible(true);
    extendEditor_->setTitle(QStringLiteral("Extended bus definition"));
    extendEditor_->setMandatory(false);

    QRegularExpression numberExpression(QString("[0-9]*"));
    QRegularExpressionValidator* numberValidator = new QRegularExpressionValidator(numberExpression, this);
    maxMastersEditor_.setValidator(numberValidator);
    maxSlavesEditor_.setValidator(numberValidator);

#if QT_VERSION > QT_VERSION_CHECK(5,3,0)
    maxMastersEditor_.setPlaceholderText(tr("unbound"));
    maxSlavesEditor_.setPlaceholderText(tr("unbound"));
#endif
    setupLayout();

    connect(&maxMastersEditor_, SIGNAL(editingFinished()), this, SLOT(onMastersChanged()), Qt::UniqueConnection);
    connect(&maxSlavesEditor_, SIGNAL(editingFinished()), this, SLOT(onSlavesChanged()), Qt::UniqueConnection);

    connect(&directConnection_, SIGNAL(toggled(bool)),
        this, SLOT(onDirectConnectionChanged(bool)), Qt::UniqueConnection);
    connect(&isBroadcast_, SIGNAL(toggled(bool)), this, SLOT(onIsBroadcastChanged(bool)), Qt::UniqueConnection);
    connect(&isAddressable_, SIGNAL(toggled(bool)),
        this, SLOT(onIsAddressableChanged(bool)), Qt::UniqueConnection);

    connect(&systemGroupEditor_, SIGNAL(contentChanged()),
        this, SLOT(onSystemNamesChanged()), Qt::UniqueConnection);

    connect(&descriptionEditor_, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()), Qt::UniqueConnection);

    connect(extendEditor_, SIGNAL(vlnvEdited()), this, SLOT(onExtendChanged()), Qt::UniqueConnection);
}

// Changed: 19.10.2026 — Also show the bus definition XML path under the joined VLNV.
//-----
// Function: BusDefGroup::setBusDef()
// Date: 04.09.2026
//-----
void BusDefGroup::setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDef)
{
    busDef_ = busDef;
    vlnvDisplay_->setVLNV(busDef_->getVlnv());
    // Changed: 19.10.2026 — Path uses LibraryInterface::getPath, same as Component Summary.
    vlnvDisplay_->setPath(library_->getPath(busDef_->getVlnv()));
    extendEditor_->setVLNV(busDef_->getExtends());

    // Changed: 04.11.2026 — Load checkboxes and description without toggled/textChanged.
    // A parent bus may replace the checkbox display in setupExtendedBus, not busDef_.
    directConnection_.blockSignals(true);
    isBroadcast_.blockSignals(true);
    isAddressable_.blockSignals(true);
    descriptionEditor_.blockSignals(true);

    directConnection_.setChecked(busDef_->getDirectConnection());
    isBroadcast_.setChecked(busDef_->getBroadcast().toBool());
    isAddressable_.setChecked(busDef_->getIsAddressable());

    maxMastersEditor_.setText(busDef_->getMaxMasters());
    maxSlavesEditor_.setText(busDef_->getMaxSlaves());

    descriptionEditor_.setPlainText(busDef_->getDescription());

    // Changed: 04.11.2026 — Always refresh the extend lock. A bus without extends
    // must re-enable constraint checkboxes left disabled by a previous document.
    setupExtendedBus();

    directConnection_.blockSignals(false);
    isBroadcast_.blockSignals(false);
    isAddressable_.blockSignals(false);
    descriptionEditor_.blockSignals(false);

    systemGroupEditor_.setItems(busDef_);
}

//-----
// Function: BusDefGroup::onDirectConnectionChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onDirectConnectionChanged(bool checked)
{
    busDef_->setDirectConnection(checked);
    emit contentChanged();
}

//-----
// Function: BusDefGroup::onIsBroadcastChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onIsBroadcastChanged(bool checked)
{
    busDef_->setBroadcast(checked);
    emit contentChanged();
}

//-----
// Function: BusDefGroup::onIsAddressableChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onIsAddressableChanged(bool checked)
{
    busDef_->setIsAddressable(checked);
    emit contentChanged();
}

//-----
// Function: BusDefGroup::onMastersChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onMastersChanged()
{
    busDef_->setMaxMasters(maxMastersEditor_.text());
    emit contentChanged();
}

//-----
// Function: BusDefGroup::onSlavesChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onSlavesChanged()
{
    busDef_->setMaxSlaves(maxSlavesEditor_.text());
    emit contentChanged();
}

//-----
// Function: BusDefGroup::onSystemNamesChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onSystemNamesChanged()
{
    QStringList systemGroupNames;
    for (int i = 0; i < systemGroupEditor_.count(); ++i)
    {
        QListWidgetItem* systemItem = systemGroupEditor_.item(i);
        QString systemName = systemItem->text();
        if (!systemGroupNames.contains(systemName))
        {
            systemGroupNames.append(systemName);
        }
    }

    busDef_->setSystemGroupNames(systemGroupNames);

    emit contentChanged();
}

//-----
// Function: BusDefGroup::onDescriptionChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onDescriptionChanged()
{
    busDef_->setDescription(descriptionEditor_.toPlainText());
    emit contentChanged();
}

//-----
// Function: BusDefGroup::onExtendChanged()
// Date: 04.09.2026
//-----
void BusDefGroup::onExtendChanged()
{
    removeSystemGroupsFromExtendedDefinition();

    busDef_->setExtends(extendEditor_->getVLNV());
    setupExtendedBus();

    systemGroupEditor_.setItems(busDef_);
    onSystemNamesChanged();

    emit contentChanged();
}

//-----
// Function: BusDefGroup::removeSystemGroupsFromExtendedDefinition()
// Date: 04.09.2026
//-----
void BusDefGroup::removeSystemGroupsFromExtendedDefinition()
{
    QSharedPointer<const AL_IPXACTModels::BusDefinition> extendedBus = getExtendedBus(busDef_);
    if (extendedBus)
    {
        QStringList currentSystemGroups = busDef_->getSystemGroupNames();
        QStringList extendSystemGroups =
            AL_KactusAPI::BusDefinitionUtils::getSystemGroups(extendedBus, library_);
        for (auto extendSystem : extendSystemGroups)
        {
            if (currentSystemGroups.contains(extendSystem))
            {
                currentSystemGroups.removeAll(extendSystem);
            }
        }

        busDef_->setSystemGroupNames(currentSystemGroups);
    }
}

//-----
// Function: BusDefGroup::setupLayout()
// Date: 04.09.2026
//-----
void BusDefGroup::setupLayout()
{
    QFormLayout* masterSlaveLayout = new QFormLayout();
    masterSlaveLayout->addRow(tr("Max masters on bus:"), &maxMastersEditor_);
    masterSlaveLayout->addRow(tr("Max slaves on bus:"), &maxSlavesEditor_);

    QGroupBox* selectionGroup = new QGroupBox(tr("Constraints"), this);

    QVBoxLayout* selectionsLayout = new QVBoxLayout(selectionGroup);
    selectionsLayout->addWidget(&directConnection_);
    selectionsLayout->addWidget(&isBroadcast_);
    selectionsLayout->addWidget(&isAddressable_);
    selectionsLayout->addLayout(masterSlaveLayout);
    selectionsLayout->addStretch();

    QGroupBox* descriptionGroup = new QGroupBox(tr("Description"), this);

    QVBoxLayout* descriptionLayout = new QVBoxLayout(descriptionGroup);
    descriptionLayout->addWidget(&descriptionEditor_);

    QGroupBox* systemGroupBox = new QGroupBox(tr("System group names"), this);

    QVBoxLayout* systemGroupLayout = new QVBoxLayout(systemGroupBox);
    systemGroupLayout->addWidget(&systemGroupEditor_);

    QGridLayout* topLayout = new QGridLayout(this);
    topLayout->addWidget(vlnvDisplay_, 0, 0, 1, 1);
    topLayout->addWidget(extendEditor_, 0, 1, 1, 1);
    topLayout->addWidget(descriptionGroup, 1, 0, 1, 1);
    topLayout->addWidget(systemGroupBox, 1, 1, 1, 1);
    topLayout->addWidget(selectionGroup, 2, 0, 1, 1);

    topLayout->setColumnStretch(0, 1);
    topLayout->setColumnStretch(1, 1);

    topLayout->setRowStretch(1, 1);

    maxMastersEditor_.setSizePolicy(QSizePolicy::Minimum, QSizePolicy::MinimumExpanding);
    maxSlavesEditor_.setSizePolicy(QSizePolicy::Minimum, QSizePolicy::MinimumExpanding);
}

//-----
// Function: BusDefGroup::setupExtendedBus()
// Date: 04.09.2026
//-----
void BusDefGroup::setupExtendedBus()
{
    QSharedPointer<const AL_IPXACTModels::BusDefinition> extendedBus = getExtendedBus(busDef_);
    if (extendedBus)
    {
        extendBusDefinition(extendedBus);
        descriptionEditor_.setPlaceholderText(extendedBus->getDescription());

        return;
    }

    removeBusExtension();
    descriptionEditor_.setPlaceholderText(QString());
}

//-----
// Function: BusDefGroup::getExtendedBus()
// Date: 04.09.2026
//-----
QSharedPointer<const AL_IPXACTModels::BusDefinition> BusDefGroup::getExtendedBus(
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const
{
    VLNV extendedVLNV = busDefinition->getExtends();
    if (extendedVLNV.isValid() && extendedVLNV.getType() == VLNV::BUSDEFINITION)
    {
        QSharedPointer<const AL_IPXACTModels::Document> extendedDocument =
            library_->getModelReadOnly(extendedVLNV);
        if (extendedDocument)
        {
            QSharedPointer<const AL_IPXACTModels::BusDefinition> extendedBus =
                extendedDocument.dynamicCast<const AL_IPXACTModels::BusDefinition>();
            if (extendedBus)
            {
                return extendedBus;
            }
        }
    }

    return QSharedPointer<const AL_IPXACTModels::BusDefinition>();
}

//-----
// Function: BusDefGroup::extendBusDefinition()
// Changed: 04.11.2026 — Parent constraint flags update the checkboxes only.
// Date: 04.09.2026
//-----
void BusDefGroup::extendBusDefinition(QSharedPointer<const AL_IPXACTModels::BusDefinition> extendedBus)
{
    // Changed: 04.11.2026 — Do not emit toggled, so the parent values are not stored in busDef_.
    SetCheckedWithoutSignals(directConnection_, extendedBus->getDirectConnection());
    SetCheckedWithoutSignals(isBroadcast_, extendedBus->getBroadcast().toBool());
    SetCheckedWithoutSignals(isAddressable_, extendedBus->getIsAddressable());

    directConnection_.setDisabled(true);
    isBroadcast_.setDisabled(true);
    isAddressable_.setDisabled(true);
}

//-----
// Function: BusDefGroup::removeBusExtension()
// Changed: 04.11.2026 — Re-enable the checkboxes and show this document's values.
// Date: 04.09.2026
//-----
void BusDefGroup::removeBusExtension()
{
    directConnection_.setDisabled(false);
    isBroadcast_.setDisabled(false);
    isAddressable_.setDisabled(false);

    if (!busDef_)
    {
        return;
    }

    // Changed: 04.11.2026 — Restore this document after a parent overlay, without toggled.
    SetCheckedWithoutSignals(directConnection_, busDef_->getDirectConnection());
    SetCheckedWithoutSignals(isBroadcast_, busDef_->getBroadcast().toBool());
    SetCheckedWithoutSignals(isAddressable_, busDef_->getIsAddressable());
}

} // namespace AL_UI_BUSDEF_EDITOR
