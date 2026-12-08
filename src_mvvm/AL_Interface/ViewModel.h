#pragma once

#include <AL_Interface/BuildOptionsH.h>

namespace AL_Interface
{
    class AL_INTERFACE_EXPORT ViewModel : public QObject
    {
        Q_OBJECT

    public:
        explicit ViewModel(QObject *parent);
        
        virtual const QAbstractItemModel* GetModelData() = 0;
        virtual void SetupSignal(QObject* qmlObject) = 0;

    };

}; // end of 'namespace AL_Interface'

