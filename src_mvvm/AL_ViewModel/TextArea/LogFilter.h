#pragma once


#include <AL_ViewModel/Base.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        class AL_VIEWMODEL_EXPORT LogFilter : public QSortFilterProxyModel
        {
            Q_OBJECT

            Q_PROPERTY(bool showException READ showException WRITE setStatusException NOTIFY filterChanged)
            Q_PROPERTY(bool showError READ showError WRITE setStatusError NOTIFY filterChanged)
            Q_PROPERTY(bool showWarning READ showWarning WRITE setStatusWarning NOTIFY filterChanged)
            Q_PROPERTY(bool showInfo READ showInfo WRITE setStatusInfo NOTIFY filterChanged)

        public:
            explicit LogFilter(QObject* parent = nullptr);

            bool showException() const;
            bool showError() const;
            bool showWarning() const;
            bool showInfo() const;

            Q_INVOKABLE void setStatusException(bool value);
            Q_INVOKABLE void setStatusError(bool value);
            Q_INVOKABLE void setStatusWarning(bool value);
            Q_INVOKABLE void setStatusInfo(bool value);

            /*!
             *  Clear all log rows from the source LogData model.
             *  Added: 05.06.2026
             *
             *  QML ModelData is this proxy; forwards to source model clear().
             */
            Q_INVOKABLE void clear();

        signals:
            void filterChanged();

        protected:
            bool filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const override;

        private:
            bool _showException = true;
            bool _showError = true;
            bool _showWarning = true;
            bool _showInfo = true;
        };
    }
};