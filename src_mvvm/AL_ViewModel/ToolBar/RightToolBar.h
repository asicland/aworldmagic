#pragma once

#include <AL_ViewModel/Base.h>


namespace AL_ViewModel
{
    class AL_VIEWMODEL_EXPORT RightToolBar : public Base
    {
        Q_OBJECT

    public:
        explicit RightToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

        virtual const QAbstractItemModel* GetModelData();
        virtual void SetupSignal(QObject* qmlObject);
    
    private slots:
        void slotDesignButtonChecked(int, bool);
        void slotDesignButtonClicked(int);
    };

};

