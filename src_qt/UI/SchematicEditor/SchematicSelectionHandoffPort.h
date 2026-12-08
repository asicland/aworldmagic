#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicSelectionAuthority;
    class SchematicSelectionOverlaySync;
    class SchematicTargetResolver;

    class SchematicSelectionHandoffPort
    {
    public:
        SchematicSelectionHandoffPort();

        void bind(SchematicSelectionAuthority* authority,
            SchematicSelectionOverlaySync* overlaySync,
            QGraphicsScene* scene,
            const SchematicTargetResolver* targetResolver);

        bool isBound() const;
        bool handoffSelectionIntent(const SchematicInterpretationContext& context) const;

    private:
        bool isMultiSelectionRequested(int modifierFlags) const;

    private:
        SchematicSelectionAuthority* authority_;
        SchematicSelectionOverlaySync* overlaySync_;
        QGraphicsScene* scene_;
        const SchematicTargetResolver* targetResolver_;
    };
}



