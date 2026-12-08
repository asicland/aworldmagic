#pragma once


#include <AL_ViewModel/Base.h>
#include <AL_ViewModel/TextArea/LogFilter.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        class AL_VIEWMODEL_EXPORT Log : public Base
        {
            Q_OBJECT

            Q_PROPERTY(QObject* ModelFilter READ GetModelFilter CONSTANT)

        public:
            explicit Log(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

            virtual const QAbstractItemModel* GetModelData();
            virtual void SetupSignal(QObject* qmlObject);

            QObject* GetModelFilter();

        private:
            LogFilter* _LogFilter;

        private slots:
            void slotLogLineDoubleClicked(int workType, int logType, const QString& message);
        };

    }
};