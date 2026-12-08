#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>



class QLabel;
class QPushButton;
class QVBoxLayout;



namespace AL_UI
{
    class SchematicEditorWidget;

    class SchematicDesignDiagramColorProfileTestDialog : public QDialog
    {
        Q_OBJECT

    public:
        explicit SchematicDesignDiagramColorProfileTestDialog(SchematicEditorWidget* editor, QWidget* parent = nullptr);

    private slots:
        void applyProfile();
        void saveProfile();
        void loadProfile();
        void resetDefaultProfile();

    private:
        enum ColorField
        {
            EditorBackground,
            ToolboxBackground,
            BlockBackground,
            IoMasterBackground,
            IoSlaveBackground,
            IoSystemBackground,
            BlockOutline,
            IoOutline,
            WireOutline,
            BlockLabel,
            IoLabel,
            BlockHighlightOutline,
            IoHighlightOutline,
            WireHighlightOutline,
            WireClockHighlightOutline,
            WireResetHighlightOutline,
            ErrorBlockBackground,
            ErrorIoBackground,
            ErrorWireOutline
        };

        struct ColorEntry
        {
            ColorField field;
            QString label;
            QLabel* valueLabel;
            QPushButton* changeButton;
        };

        void buildUi();
        void addSection(QVBoxLayout* layout,
            const QString& title,
            const QVector<QPair<ColorField, QString>>& fields);
        void chooseColor(ColorField field);
        void refreshUi();
        QColor colorForField(ColorField field) const;
        void setColorForField(ColorField field, const QColor& color);
        QString fieldName(ColorField field) const;

    private:
        SchematicEditorWidget* editor_;
        SchematicDesignDiagramColorProfile profile_;
        QVector<ColorEntry> entries_;
    };
}



