#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicConnectionHandoffPort;
    class SchematicEditingHandoffPort;
    class SchematicSelectionHandoffPort;
    class SchematicVisibilityHandoffPort;

    class SchematicExecutionDispatcher
    {
    public:
        SchematicExecutionDispatcher();

        void setSelectionHandoffPort(SchematicSelectionHandoffPort* selectionHandoffPort);
        void setConnectionHandoffPort(SchematicConnectionHandoffPort* connectionHandoffPort);
        void setVisibilityHandoffPort(SchematicVisibilityHandoffPort* visibilityHandoffPort);
        void setEditingHandoffPort(SchematicEditingHandoffPort* editingHandoffPort);

        void dispatch(const SchematicInterpretationContext& context) const;

    private:
        SchematicSelectionHandoffPort* selectionHandoffPort_;
        SchematicConnectionHandoffPort* connectionHandoffPort_;
        SchematicVisibilityHandoffPort* visibilityHandoffPort_;
        SchematicEditingHandoffPort* editingHandoffPort_;
    };
}



