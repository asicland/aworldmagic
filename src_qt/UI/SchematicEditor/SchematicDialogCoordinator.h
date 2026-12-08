#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicDialogCoordinator : public QObject
    {
        Q_OBJECT

    public:
        explicit SchematicDialogCoordinator(QObject* parent = nullptr);
    };
}



