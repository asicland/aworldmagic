#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/LogFilter.h>



namespace AL_ViewModel
{
	namespace TextArea
	{
		LogFilter::LogFilter(QObject* parent)
			: QSortFilterProxyModel(parent)
		{

		}

        bool LogFilter::showException() const
        {
            return _showException;
        }

        bool LogFilter::showError() const
        {
            return _showError;
        }
        
        bool LogFilter::showWarning() const
        {
            return _showWarning;
        }

        bool LogFilter::showInfo() const
        {
            return _showInfo;
        }

        void LogFilter::setStatusException(bool value)
        {
            if (_showException == value)
            {
                return;
            }

            _showException = value;
            invalidateFilter();

            emit filterChanged();
        }

        void LogFilter::setStatusError(bool value)
        {
            if (_showError == value)
            {
                return;
            }

            _showError = value;
            invalidateFilter();
            
            emit filterChanged();
        }

        void LogFilter::setStatusWarning(bool value)
        {
            if (_showWarning == value)
            {
                return;
            }

            _showWarning = value;
            invalidateFilter();
            
            emit filterChanged();
        }

        void LogFilter::setStatusInfo(bool value)
        {
            if (_showInfo == value)
            {
                return;
            }

            _showInfo = value;
            invalidateFilter();
            
            emit filterChanged();
        }

        //-----------------------------------------------------------------------------
        // Function: LogFilter::clear()
        // Date: 05.06.2026
        // Forwards to LogData::clear() on the source model (QML ModelData is this proxy).
        //-----------------------------------------------------------------------------
        void LogFilter::clear()
        {
            if (QObject* source = sourceModel())
            {
                QMetaObject::invokeMethod(source, "clear");
            }
        }

        bool LogFilter::filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const
        {
            QModelIndex index = sourceModel()->index(sourceRow, 1, sourceParent);

            int logType = sourceModel()->data(index).toInt();

            switch (logType)
            {
            case static_cast<int>(ELogType::Warning):
                return _showWarning;

            case static_cast<int>(ELogType::Error):
                return _showError;

            case static_cast<int>(ELogType::Exception):
                return _showException;

            case static_cast<int>(ELogType::Info):
                return _showInfo;

            default:
                return _showInfo;
            }
        }
	}

}; // end of 'namespace AL_ViewModels'

