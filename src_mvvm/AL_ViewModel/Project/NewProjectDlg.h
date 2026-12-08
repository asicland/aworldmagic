#pragma once


#include <AL_ViewModel/BaseDlg.h>

namespace AL_ViewModel
{
    namespace Project
    {
        class AL_VIEWMODEL_EXPORT NewProjectDlg : public BaseDlg
        {
            Q_OBJECT

        private:
        

        public:
            explicit NewProjectDlg(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

            virtual const QAbstractItemModel* GetModelData();
            virtual void SetupSignal(QObject* qmlObject);

        private slots:
            // Changed: 25.08.2026 — Accept socName for V1 layout folder prefix.
            void slotCreateProject(QString, QString, QString, QString, QString, int);
        };

    }

};
