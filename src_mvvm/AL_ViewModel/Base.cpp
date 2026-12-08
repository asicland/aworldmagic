#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/Base.h>

namespace AL_ViewModel
{
	namespace
	{
		QString buildDirectoryPathFromItem(AL_KactusAPI::LibraryItem* item)
		{
			if (item == nullptr)
			{
				return "";
			}

			QString filePath = "/" + item->name();
			AL_KactusAPI::LibraryItem* parentItem = item->parent();

			while (parentItem != nullptr && parentItem->getLevel() != AL_KactusAPI::LibraryItem::Level::ROOT)
			{
				filePath = "/" + parentItem->name() + filePath;
				parentItem = parentItem->parent();
			}

			filePath += "/";
			return filePath;
		}

		VLNV buildComponentVlnvFromItem(AL_KactusAPI::LibraryItem* item)
		{
			QString vendor = "";
			QString library = "";
			QString name = "";
			QString version = "";

			AL_KactusAPI::LibraryItem* currentItem = item;
			while (currentItem != nullptr && currentItem->getLevel() != AL_KactusAPI::LibraryItem::Level::ROOT)
			{
				switch (currentItem->getLevel())
				{
				case AL_KactusAPI::LibraryItem::Level::VENDOR:
					vendor = currentItem->name();
					break;
				case AL_KactusAPI::LibraryItem::Level::LIBRARY:
					library = currentItem->name();
					break;
				case AL_KactusAPI::LibraryItem::Level::NAME:
					name = currentItem->name();
					break;
				case AL_KactusAPI::LibraryItem::Level::VERSION:
					version = currentItem->name();
					break;
				case AL_KactusAPI::LibraryItem::Level::ROOT:
				default:
					break;
				}

				currentItem = currentItem->parent();
			}

			VLNV vlnv;
			vlnv.setType(VLNV::COMPONENT);
			vlnv.setVendor(vendor);
			vlnv.setLibrary(library);
			vlnv.setName(name);
			vlnv.setVersion(version);
			return vlnv;
		}
	}

	Base::Base(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
		: AL_Interface::ViewModel(parent)
		,_ModelMain(modelMain)
	{


	}

	QSharedPointer<AL_Interface::ModelMain> Base::GetModelMain()
	{
		return _ModelMain;
	}

	VLNV Base::ConvertToVlnv(QVariant modelData, QSharedPointer<QSortFilterProxyModel> filter)
	{
		VLNV vlnv;
		vlnv.setType(VLNV::COMPONENT);

		if (filter.isNull())
		{
			return vlnv;
		}

		QModelIndex currentIndex = modelData.value<QModelIndex>();
		if (!currentIndex.isValid())
		{
			return vlnv;
		}

		QModelIndex sourceIndex = filter->mapToSource(currentIndex);
		if (!sourceIndex.isValid())
		{
			return vlnv;
		}

		auto* item = static_cast<AL_KactusAPI::LibraryItem*>(sourceIndex.internalPointer());
		if (item == nullptr)
		{
			return vlnv;
		}

		return buildComponentVlnvFromItem(item);
	}

	//-----
	// Function: Base::VlnvFromLibraryItem()
	// Date: 19.10.2026
	// Returns LibraryItem::getVLNV(), mapping through the proxy when one is set.
	//-----
	VLNV Base::VlnvFromLibraryItem(QVariant modelData, QSortFilterProxyModel* filter)
	{
		QModelIndex index = modelData.value<QModelIndex>();
		if (!index.isValid())
		{
			return VLNV();
		}

		if (filter != nullptr)
		{
			index = filter->mapToSource(index);
			if (!index.isValid())
			{
				return VLNV();
			}
		}

		auto* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
		if (item == nullptr)
		{
			return VLNV();
		}

		return item->getVLNV();
	}

	QString Base::ConvertToDir(QVariant modelData)
	{
		QModelIndex currentIndex = modelData.value<QModelIndex>();
		if (!currentIndex.isValid())
		{
			return "";
		}

		auto* item = static_cast<AL_KactusAPI::LibraryItem*>(currentIndex.internalPointer());
		return buildDirectoryPathFromItem(item);
	}

	QString Base::ConvertToDir(QVariant modelData, QSharedPointer<QSortFilterProxyModel> filter)
	{
		QModelIndex currentIndex = modelData.value<QModelIndex>();
		if (!currentIndex.isValid() || filter.isNull())
		{
			return "";
		}

		QModelIndex sourceIndex = filter->mapToSource(currentIndex);
		if (!sourceIndex.isValid())
		{
			return "";
		}

		auto* item = static_cast<AL_KactusAPI::LibraryItem*>(sourceIndex.internalPointer());
		return buildDirectoryPathFromItem(item);
	}

	QString Base::ConvertToFileDir(QVariant modelData, QSharedPointer<QSortFilterProxyModel> filter)
	{
		QString filePath = "";

		QModelIndex currentIndex = modelData.value<QModelIndex>();

		if (currentIndex.isValid())
		{
			QModelIndex sourceIndex = filter->mapToSource(currentIndex);

			filePath = filter->sourceModel()->data(sourceIndex, QFileSystemModel::FilePathRole).toString();
			
			QFileInfo fileInfo(filePath);

			if (fileInfo.isFile())
			{
				filePath = fileInfo.absolutePath();
			}

			filePath += "/";
		}

		return filePath;
	}
	
}; // end of 'namespace AL_ViewModel'


