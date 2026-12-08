#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicDesignDiagramColorProfile
    {
        QColor editorBackground;
        QColor toolboxBackground;
        QColor toolboxPanelBackground;

        QColor blockBackground;
        QColor topIoBlockBackground;
        QColor blockTitleBand;
        QColor topIoTitleBand;
        QColor ioMasterBackground;
        QColor ioSlaveBackground;
        QColor ioSystemBackground;

        QColor blockOutline;
        QColor topIoBlockOutline;
        QColor ioOutline;
        QColor ioSlaveOutline;
        QColor ioSystemOutline;
        QColor wireOutline;

        QColor blockLabel;
        QColor ioLabel;

        QColor blockHighlightOutline;
        QColor ioHighlightOutline;
        QColor wireHighlightOutline;
        QColor wireClockHighlightOutline;
        QColor wireResetHighlightOutline;

        QColor errorBlockBackground;
        QColor errorIoBackground;
        QColor errorWireOutline;

        static SchematicDesignDiagramColorProfile defaultProfile()
        {
            SchematicDesignDiagramColorProfile profile;
            profile.editorBackground = QColor(30, 30, 34);

            profile.toolboxBackground = QColor("#333333");
            profile.toolboxPanelBackground = QColor("#333333");

            profile.blockBackground = QColor(46, 52, 63);
            profile.topIoBlockBackground = QColor(38, 55, 69);
            profile.blockTitleBand = QColor(60, 73, 90);
            profile.topIoTitleBand = QColor(53, 91, 116);
            profile.ioMasterBackground = QColor(86, 170, 255);
            profile.ioSlaveBackground = QColor(89, 184, 115);
            profile.ioSystemBackground = QColor(163, 118, 255);

            profile.blockOutline = QColor(112, 126, 148);
            profile.topIoBlockOutline = QColor(78, 140, 180);
            profile.ioOutline = QColor(42, 108, 178);
            profile.ioSlaveOutline = QColor(42, 128, 74);
            profile.ioSystemOutline = QColor(116, 82, 178);
            profile.wireOutline = QColor(160, 166, 176);

            profile.blockLabel = QColor(235, 239, 245);
            profile.ioLabel = QColor(220, 226, 236);

            profile.blockHighlightOutline = QColor(90, 170, 255);
            profile.ioHighlightOutline = QColor(124, 197, 255);
            profile.wireHighlightOutline = QColor(255, 224, 118);
            profile.wireClockHighlightOutline = QColor(255, 184, 72);
            profile.wireResetHighlightOutline = QColor(88, 224, 146);

            profile.errorBlockBackground = QColor(255, 112, 52);
            profile.errorIoBackground = QColor(255, 112, 52);
            profile.errorWireOutline = QColor(255, 112, 52);

            return profile;
        }
    };
}



