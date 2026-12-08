#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Utils/String/Filter.h>

#include "BusInterfacesFilter_AL.h"


namespace AL_UI
{
	BusInterfacesFilter_AL::BusInterfacesFilter_AL(AL_KactusAPI::BusInterfaceInterface* busInterface, QObject* parent)
		: QSortFilterProxyModel(parent), _FilterString("")
	{
		connect(AwmSignal2::GetInst(), &AwmSignal2::signalComponentEditorBusInterfacesFilterStringSent, this, &BusInterfacesFilter_AL::slotComponentEditorBusInterfacesFilterStringSent);
	}

	/*bool BusInterfacesFilter_AL::portIsAccepted(QString const& portName) const
	{
		return true;
	}*/

	bool BusInterfacesFilter_AL::filterAcceptsRow(int source_row, const QModelIndex& source_parent) const
	{
		const int nameColumn = 0;

		QModelIndex busNameIndex = sourceModel()->index(source_row, nameColumn, source_parent);
		QString busName = busNameIndex.data(Qt::DisplayRole).toString();

#if 0
		QString filter;
		if (_FilterString.length() > 0) {
			filter = _FilterString;
		}
		else {
			filter = "*uart*";
		}
#endif

		ALOGD(busName);

		bool isAvail = AL_Comm::Utils::String::Filter::IsAvail(_FilterString, busName);
		if (!isAvail) {
			return false;
		}

		/*if (!portIsAccepted(portNameIndex.data(Qt::DisplayRole).toString()))
		{
			return false;
		}*/

		return QSortFilterProxyModel::filterAcceptsRow(source_row, source_parent);
	}

	void BusInterfacesFilter_AL::slotComponentEditorBusInterfacesFilterStringSent(QString filterString)
	{
		_FilterString = filterString;
		this->invalidateFilter();
	}

}