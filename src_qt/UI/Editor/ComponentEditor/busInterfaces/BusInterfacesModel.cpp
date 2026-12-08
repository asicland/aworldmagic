#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

//-----------------------------------------------------------------------------
// File: BusInterfacesModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 15.06.2012
//
// Description:
// The model that manages the objects for BusInterfacesEditor.
//-----------------------------------------------------------------------------

#include "BusInterfacesModel.h"
#include "BusInterfaceColumns.h"

#include <IPXACTModels/AbstractionDefinition/AbstractionDefinition.h>
#include <KactusAPI/GlobalLibraryHandler.h>

#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsExpressionCalculators/ReferenceCalculator.h>

namespace AL_UI
{

    //-----
    // Function: BusInterfacesModel::BusInterfacesModel()
    // Changed: 18.10.2026 — Store referenceLibrary for AbsDef drop checks. Null keeps libHandler_.
    //-----
    BusInterfacesModel::BusInterfacesModel(AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, AL_KactusAPI::BusInterfaceInterface* busInterface, QObject *parent,
        AL_KactusAPI::LibraryInterface* referenceLibrary):
    QAbstractTableModel(parent),
    libHandler_(libHandler),
    _ReferenceLibrary(referenceLibrary),
    busInterface_(busInterface),
    parameterFinder_(parameterFinder)
    {
        Q_ASSERT(libHandler_);

#ifdef __AL_AWM_MODIFY__
        //connect(AwmSignal2::GetInst(), &AwmSignal2::signalComponentEditorBusInterfacesModelUpdate, this, &BusInterfacesModel::slotComponentEditorBusInterfacesModelUpdate);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalComponentEditorBusInterfacesModelCopyAndPasteTheseBuses, this, &BusInterfacesModel::slotComponentEditorBusInterfacesModelCopyAndPasteTheseBuses);
#endif
    }

    //-----
    // Function: BusInterfacesModel::GetBusInterfaceApi()
    // Date: 10.09.2026
    //-----
    AL_KactusAPI::BusInterfaceInterface* BusInterfacesModel::GetBusInterfaceApi() const
    {
        return busInterface_;
    }

    //-----
    // Function: BusInterfacesModel::SetImportBatchMode()
    // Date: 10.09.2026
    // Suppress tree/editor thrash while Import from Excel/CSV fills many rows.
    //-----
    void BusInterfacesModel::SetImportBatchMode(bool enabled)
    {
        _ImportBatchMode = enabled;
    }

    //-----
    // Function: BusInterfacesModel::EndImportBatch()
    // Date: 10.09.2026
    // Replay busifAdded for each row so the CompEditor tree matches the model, then
    // one contentChanged for dirty/mark refresh.
    //-----
    void BusInterfacesModel::EndImportBatch()
    {
        _ImportBatchMode = false;
        int const count = busInterface_->itemCount();
        for (int row = 0; row < count; ++row)
        {
            emit busifAdded(row);
        }
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::rowCount()
    //-----------------------------------------------------------------------------
    int BusInterfacesModel::rowCount(QModelIndex const& parent) const
    {
	    if (parent.isValid())
        {
		    return 0;
	    }

        return busInterface_->itemCount();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::columnCount()
    //-----------------------------------------------------------------------------
    int BusInterfacesModel::columnCount(QModelIndex const& parent) const
    {
	    if (parent.isValid())
        {
		    return 0;
	    }

	    return BusInterfaceColumns::COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags BusInterfacesModel::flags(QModelIndex const& index) const
    {
	    if (!index.isValid())
        {
		    return Qt::NoItemFlags;
	    }
        // Changed: 18.10.2026 — Only the abstraction definition column accepts a drop.
        // Bus definition is filled from the dropped AbsDef busType.
	    else if (index.column() == BusInterfaceColumns::ABSDEF)
        {
            return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsDropEnabled;
	    }
        else if (index.column() == BusInterfaceColumns::BUSDEF)
        {
            return Qt::ItemIsSelectable | Qt::ItemIsEnabled;
        }

	    return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant BusInterfacesModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
	    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        {
		    return QVariant();
        }

        if (section == BusInterfaceColumns::NAME)
        {
            return tr("Name");
        }
        else if (section == BusInterfaceColumns::BUSDEF)
        {
            return tr("Bus definition");
        }
        else if (section == BusInterfaceColumns::ABSDEF)
        {
            return tr("Abstraction definition");
        }
        else if (section == BusInterfaceColumns::INTERFACE_MODE)
        {
            return tr("Interface mode");
        }
        else if (section == BusInterfaceColumns::DESCRIPTION)
        {
            return tr("Description");
        }
        else
        {
            return QVariant();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::data()
    //-----------------------------------------------------------------------------
    QVariant BusInterfacesModel::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid() || index.row() < 0 || index.row() >= busInterface_->itemCount())
        {
		    return QVariant();
	    }

        std::string busName = busInterface_->getIndexedItemName(index.row());
	    if (role == Qt::DisplayRole || (
            (role == Qt::EditRole || role == Qt::ToolTipRole) && index.column() != BusInterfaceColumns::DESCRIPTION))
        {
            if (index.column() == BusInterfaceColumns::NAME)
            {
                return QString::fromStdString(busName);
            }
            else if (index.column() == BusInterfaceColumns::BUSDEF)
            {
                return busInterface_->getBusType(busName).toString(":");
            }
            else if (index.column() == BusInterfaceColumns::ABSDEF)
            {
                if (role == Qt::ToolTipRole)
                {
                    QStringList references;
                    for (auto abstractionReference : busInterface_->getAbstractionReferences(busName))
                    {
                        references.append(QString::fromStdString(abstractionReference));
                    }

                    return references.join("\n");
                }
                else
                {
                    return QString::fromStdString(busInterface_->getAbstractionReferenceString(busName));
                }
            }
            else if (index.column() == BusInterfaceColumns::INTERFACE_MODE)
            {
                // Changed: 10.09.2026 — Show blank for unset mode (not the literal "undefined").
                if (busInterface_->getMode(busName) == General::INTERFACE_MODE_COUNT)
                {
                    return QString();
                }
                return QString::fromStdString(busInterface_->getModeString(busName));
            }
            else if (index.column() == BusInterfaceColumns::DESCRIPTION)
            {
                return QString::fromStdString(busInterface_->getDescription(busName)).replace(
                    QRegularExpression("\n.*$", QRegularExpression::DotMatchesEverythingOption), "...");
            }
            else
            {
                return QVariant();
            }
	    }
        else if ((role == Qt::EditRole || role == Qt::ToolTipRole) && 
            index.column() == BusInterfaceColumns::DESCRIPTION)
        {
            return QString::fromStdString(busInterface_->getDescription(busName));
        }
	    else if (role == Qt::ForegroundRole)
        {
            if (index.column() == BusInterfaceColumns::NAME && busInterface_->itemHasValidName(busName))
            {
                return KactusColors::REGULAR_TEXT;     
            }
            else if (index.column() == BusInterfaceColumns::BUSDEF && busInterface_->hasValidBusType(busName))
            {
                return KactusColors::REGULAR_TEXT;
            }
            else if (index.column() == BusInterfaceColumns::ABSDEF && busInterface_->hasValidAbstractionTypes(busName))
            {
                return KactusColors::REGULAR_TEXT;
            }
            else if (index.column() == BusInterfaceColumns::INTERFACE_MODE &&
                busInterface_->getMode(busName) != General::INTERFACE_MODE_COUNT)
            {
                return KactusColors::REGULAR_TEXT;  
            }
            else if (index.column() == BusInterfaceColumns::DESCRIPTION)
            {
                return KactusColors::REGULAR_TEXT;
            }
            else
            {
                return KactusColors::ERROR;
            }
	    }
	    else if (role == Qt::BackgroundRole)
        {
            if (index.column() == BusInterfaceColumns::NAME ||
                index.column() == BusInterfaceColumns::BUSDEF ||
                index.column() == BusInterfaceColumns::INTERFACE_MODE)
            {
                return KactusColors::MANDATORY_FIELD;
            }
            else
            {
                return KactusColors::REGULAR_FIELD;
            }
	    }
	    else 
        {
		    return QVariant();
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::setData()
    //-----------------------------------------------------------------------------
    bool BusInterfacesModel::setData(QModelIndex const& index, const QVariant& value, int role)
    {
        if (!index.isValid() || index.row() < 0 || index.row() >= busInterface_->itemCount())
        {
		    return false;
	    }

        std::string busName = busInterface_->getIndexedItemName(index.row());
        std::string valueString = value.toString().toStdString();
	    if (role == Qt::EditRole)
        {
            if (index.column() == BusInterfaceColumns::NAME)
            {
                busInterface_->setName(busName, valueString);
            }
            else if (index.column() == BusInterfaceColumns::BUSDEF)
            {
                VLNV busType = VLNV(VLNV::BUSDEFINITION, value.toString(), ":");
                if (!busType.isValid())
                {
                    return false;
                }

                busInterface_->setBustype(busName, busType.getVendor().toStdString(),
                    busType.getLibrary().toStdString(), busType.getName().toStdString(),
                    busType.getVersion().toStdString());
            }
            else if (index.column() == BusInterfaceColumns::ABSDEF)
            {
                if (value.toString().isEmpty())
                {
                    busInterface_->removeAbstractionTypes(busName);
                }
                else
                {
                    QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> absType(new AL_IPXACTModels::ConfigurableVLNVReference(VLNV(
                        VLNV::ABSTRACTIONDEFINITION, value.toString(), ":")));
                    if (!absType->isValid())
                    {
                        return false;
                    }

                    busInterface_->addAbstractionType(busName, absType->getVendor().toStdString(),
                        absType->getLibrary().toStdString(), absType->getName().toStdString(),
                        absType->getVersion().toStdString());
                }
            }
            else if (index.column() == BusInterfaceColumns::INTERFACE_MODE)
            {
                busInterface_->setMode(busName, valueString);
            }
            else if (index.column() == BusInterfaceColumns::DESCRIPTION)
            {
                busInterface_->setDescription(busName, valueString);
            }
            else
            {
                return false;
            }
    
		    emit dataChanged(index, index);
            // Changed: 10.09.2026 — Skip contentChanged during Excel/CSV batch import.
            if (!_ImportBatchMode)
            {
		        emit contentChanged();
            }
		    return true;
	    }
	    else
        {
		    return false;
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::supportedDropActions()
    //-----------------------------------------------------------------------------
    Qt::DropActions BusInterfacesModel::supportedDropActions() const
    {
        return Qt::CopyAction | Qt::MoveAction;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::mimeTypes()
    //-----------------------------------------------------------------------------
    QStringList BusInterfacesModel::mimeTypes() const
    {
        QStringList types(QAbstractTableModel::mimeTypes());
        types << "application/x-qt-image";
        return types;
    }

    //-----
    // Function: BusInterfacesModel::dropMimeData()
    // Changed: 18.10.2026 — Accept only an AbsDef from the editor library and fill Bus definition
    // from that file's busType. Reject BusDef drops.
    //-----
    bool BusInterfacesModel::dropMimeData(QMimeData const* data, Qt::DropAction action, int row, int column, 
        QModelIndex const& parent)
    {
        if (action == Qt::IgnoreAction)
        {
            return true;
        }

        // Dropped data must be directly on parent.
        if (row != -1 || column != -1 || !parent.isValid() || row > rowCount())
        {
            return false;
        }

        QVariant variant = data->imageData();
        if (!variant.canConvert<VLNV>())
        {
            return false;
        }

        VLNV vlnv = variant.value<VLNV>();

        // Changed: 18.10.2026 — Accept only an abstraction definition that belongs to the
        // editor library, then fill Bus definition from ipxact:busType in that same library.
        if (parent.column() != BusInterfaceColumns::ABSDEF)
        {
            return false;
        }

        // Library name shown in the error dialog. Added: 18.10.2026
        const QString libraryName = DropReferenceLibraryName();
        AL_KactusAPI::LibraryInterface* referenceLibrary = DropReferenceLibrary();

        if (vlnv.getType() != VLNV::ABSTRACTIONDEFINITION ||
            !referenceLibrary->contains(vlnv) ||
            referenceLibrary->getDocumentType(vlnv) != VLNV::ABSTRACTIONDEFINITION)
        {
            ReportDropError(QStringLiteral("The abstraction definition is not in the %1.\n%2")
                .arg(libraryName, vlnv.toString(":")));
            return false;
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef =
            referenceLibrary->getModelReadOnly(vlnv).staticCast<AL_IPXACTModels::AbstractionDefinition const>();
        if (absDef.isNull())
        {
            ReportDropError(QStringLiteral("The abstraction definition is not in the %1.\n%2")
                .arg(libraryName, vlnv.toString(":")));
            return false;
        }

        // Bus definition referenced by the dropped abstraction definition. Added: 18.10.2026
        const VLNV busType = absDef->getBusType();
        if (!busType.isValid() ||
            !referenceLibrary->contains(busType) ||
            referenceLibrary->getDocumentType(busType) != VLNV::BUSDEFINITION)
        {
            // VLNV printed when the AbsDef has no usable bus type. Added: 18.10.2026
            const QString busVlnvText = busType.isValid() ? busType.toString(":") : vlnv.toString(":");
            ReportDropError(QStringLiteral("The referenced bus definition is not in the %1.\n%2")
                .arg(libraryName, busVlnvText));
            return false;
        }

        setData(index(parent.row(), BusInterfaceColumns::ABSDEF), vlnv.toString(":"));
        setData(index(parent.row(), BusInterfaceColumns::BUSDEF), busType.toString(":"));
        emit contentChanged();

        return true;
    }

    //-----
    // Function: BusInterfacesModel::DropReferenceLibrary()
    // Date: 18.10.2026
    // Returns the library that must contain a dropped AbsDef and its bus type.
    //-----
    AL_KactusAPI::LibraryInterface* BusInterfacesModel::DropReferenceLibrary() const
    {
        if (_ReferenceLibrary != nullptr)
        {
            return _ReferenceLibrary;
        }

        return libHandler_;
    }

    //-----
    // Function: BusInterfacesModel::DropReferenceLibraryName()
    // Date: 18.10.2026
    // Names the drop library for the error dialog.
    //-----
    QString BusInterfacesModel::DropReferenceLibraryName() const
    {
        if (dynamic_cast<AL_KactusAPI::GlobalLibraryHandler*>(DropReferenceLibrary()) != nullptr)
        {
            return QStringLiteral("Global Library");
        }

        return QStringLiteral("Project Library");
    }

    //-----
    // Function: BusInterfacesModel::ReportDropError()
    // Date: 18.10.2026
    // Shows the bus-interface drop error. The caller does not change the row.
    //-----
    void BusInterfacesModel::ReportDropError(QString const& message) const
    {
        emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
            QStringLiteral("Bus interface"),
            message);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::onAddItem()
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::onAddItem(QModelIndex const& index)
    {
        int row = busInterface_->itemCount();

	    // if the index is valid then add the item to the correct position
	    if (index.isValid())
        {
		    row = index.row();
	    }

	    beginInsertRows(QModelIndex(), row, row);
        busInterface_->addBusInterface(row);
	    endInsertRows();

        // Changed: 10.09.2026 — Defer busifAdded/contentChanged until EndImportBatch().
        if (!_ImportBatchMode)
        {
	        emit busifAdded(row);
	        emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::onRemoveItem()
    // Changed: 24.10.2026 — Remove the source-row shared pointer. Emit
    // busifRemoved and contentChanged only when the component list shrinks,
    // so a failed remove cannot hide the row while save writes it again.
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::onRemoveItem(QModelIndex const& index)
    {
	    // don't remove anything if index is invalid
        if (!index.isValid() || index.row() < 0 || index.row() >= busInterface_->itemCount())
        {
		    return;
	    }

        int const row = index.row();
        int const countBefore = busInterface_->itemCount();

        // Changed: 24.10.2026 — Clear expressions while the row name is still
        // valid, then drop that pointer. endRemoveRows stays paired with
        // beginRemoveRows; the row is not reported removed unless the count drops.
        removeReferencesFromExpressions(row);

	    beginRemoveRows(QModelIndex(), row, row);
        bool const removed = busInterface_->removeIndexedBusInterface(row);
	    endRemoveRows();

        if (!removed || busInterface_->itemCount() >= countBefore)
        {
            return;
        }

	    // inform navigation tree that file set has been removed
	    emit busifRemoved(row);

	    // tell also parent widget that contents have been changed
	    emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::onRemoveAllItems()
    // Date: 10.09.2026
    // Bulk-clear all bus interfaces once (Remove all rows / Import clear).
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::onRemoveAllItems()
    {
        int const count = busInterface_->itemCount();
        if (count <= 0)
        {
            return;
        }

        beginResetModel();

        // Remove from bottom so indexed names stay valid. Added: 10.09.2026
        // Changed: 24.10.2026 — Remove each source-row pointer, not the first name match.
        for (int row = count - 1; row >= 0; --row)
        {
            removeReferencesFromExpressions(row);
            busInterface_->removeIndexedBusInterface(row);
        }

        endResetModel();

        // Changed: 24.10.2026 — Do not report the rows removed when the list did not shrink.
        if (busInterface_->itemCount() >= count)
        {
            return;
        }

        // Notify the component tree from highest child index downward. Added: 10.09.2026
        for (int row = count - 1; row >= 0; --row)
        {
            emit busifRemoved(row);
        }

        // Changed: 10.09.2026 — Defer contentChanged when Excel/CSV import batch is active.
        if (!_ImportBatchMode)
        {
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: businterfacesmodel::removeReferencesFromExpressions()
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::removeReferencesFromExpressions(int busInterfaceIndex)
    {
        std::string busName = busInterface_->getIndexedItemName(busInterfaceIndex);

        QStringList expressions;
        for (auto singleExpression : busInterface_->getAllExpressions(busName))
        {
            expressions.append(QString::fromStdString(singleExpression));
        }

        ReferenceCalculator referenceCalculator(parameterFinder_);
        QMap<QString, int> referencedParameters = referenceCalculator.getReferencedParameters(expressions);

        foreach(QString referencedId, referencedParameters.keys())
        {
            for (int i = 0; i < referencedParameters.value(referencedId); ++i)
            {
                emit decreaseReferences(referencedId);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::onMoveItem()
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::onMoveItem(QModelIndex const& originalPos, QModelIndex const& newPos)
    {
        // if there was no item in the starting point
        if (!originalPos.isValid() || originalPos == newPos || originalPos.row() < 0 ||
            originalPos.row() >= busInterface_->itemCount())
        {
            return;
        }

        int source = originalPos.row();
        int target = 0;

        beginResetModel();
        busInterface_->swapBusInterfaces(originalPos.row(), newPos.row());
        endResetModel();

        if (!newPos.isValid() || newPos.row() < 0 || newPos.row() >= busInterface_->itemCount())
        {
            target = busInterface_->itemCount() - 1;
        }
        else
        {
            target = newPos.row();
        }

        emit busIfMoved(source, target);
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::onCopyRows()
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::onCopyRows(QModelIndexList indexList)
    {
        std::vector<int> busIndexes;
        for (auto index : indexList)
        {
            busIndexes.push_back(index.row());
        }
    
        busInterface_->copyRows(busIndexes);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesModel::onPasteRows()
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::onPasteRows()
    {
        int pastedBusCount = busInterface_->getPasteRowCount();
        if (pastedBusCount == 0)
        {
            return;
        }

        int rowBegin = busInterface_->itemCount();
        int rowEnd = rowBegin + pastedBusCount - 1;

        beginInsertRows(QModelIndex(), rowBegin, rowEnd);

        busInterface_->pasteRows();

        for (int i = rowBegin; i <= rowEnd; ++i)
        {
            emit busifAdded(i);
            increaseReferencesInPastedBus(QString::fromStdString(busInterface_->getIndexedItemName(i)));
        }

        endInsertRows();

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: businterfacesmodel::increaseReferencesInPastedBus()
    //-----------------------------------------------------------------------------
    void BusInterfacesModel::increaseReferencesInPastedBus(QString const& busName)
    {
        QMap<QString, int> referencedParameters = getReferencedParameters(busName);

        QMapIterator<QString, int> refParameterIterator(referencedParameters);
        while (refParameterIterator.hasNext())
        {
            refParameterIterator.next();
            for (int i = 0; i < refParameterIterator.value(); ++i)
            {
                emit increaseReferences(refParameterIterator.key());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: businterfacesmodel::getReferencedParameters()
    //-----------------------------------------------------------------------------
    QMap<QString, int> BusInterfacesModel::getReferencedParameters(QString const& busName) const
    {
        auto expressionList = busInterface_->getAllExpressions(busName.toStdString());
        QStringList expressionListQT;
        for (auto expression : expressionList)
        {
            expressionListQT.append(QString::fromStdString(expression));
        }

        ReferenceCalculator refCalculator(parameterFinder_);

        return refCalculator.getReferencedParameters(expressionListQT);
    }

#ifdef __AL_AWM_MODIFY__
    void BusInterfacesModel::slotComponentEditorBusInterfacesModelUpdate()
    {
        //this->beginResetModel();
        //this->endResetModel();
    }

    void BusInterfacesModel::slotComponentEditorBusInterfacesModelCopyAndPasteTheseBuses(const QStringList& busNames)
    {
        AL_KactusAPI::BusInterfaceInterface* busesIf = busInterface_;
        Q_ASSERT(busesIf);

        int addedBusCount = busNames.count();
        int rowBegin = busesIf->itemCount();
        int rowEnd = rowBegin + addedBusCount - 1;

        ////////////////////////////////////////
        //How to insert row

        //step1. start to iscrease row-cound of Model
        beginInsertRows(QModelIndex(), rowBegin, rowEnd);


        //step2. add wire port to real data, PortInterface
        for (int i = 0; i < addedBusCount; i++) {
            std::string busName = busNames[i].toStdString();
            busesIf->CopyThisBus(busName);
        }
        //step3. end to iscrease row-cound of Model
        endInsertRows();


        for (int i = rowBegin; i <= rowEnd; ++i)
        {
            emit busifAdded(i);
            increaseReferencesInPastedBus(QString::fromStdString(busInterface_->getIndexedItemName(i)));
        }
        
        // tell also parent widget that contents have been changed
        emit contentChanged();
    }

#endif

}; // end of 'namespace AL_UI'