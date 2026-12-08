#pragma once



#include <AL_ViewModel/BuildOptionsH.h>

#include <AL_ViewModel/Base.h>

#include <AL_ViewModel/TextArea/DesignerCommand/Manager.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        class AL_VIEWMODEL_EXPORT DesignerShell : public Base
        {
            Q_OBJECT

        private:
            QObject* _QmlObject;
            QSharedPointer<DesignerCommand::Manager> _CommandManager;

        public:
            explicit DesignerShell(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

        public:
            virtual const QAbstractItemModel* GetModelData() override;
            virtual void SetupSignal(QObject* qmlObject) override;

        public slots:
            void slotCommandEntered(QString);
        };
    }
};
