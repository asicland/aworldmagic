#pragma once



#include <UI/BuildOptionsH.h>

#include <QToolButton>



class QStackedWidget;



namespace AL_UI
{
    class VerticalEditorTabButton : public QToolButton
    {
    public:
        explicit VerticalEditorTabButton(QWidget* parent = nullptr)
            : QToolButton(parent)
        {

        }

    protected:
        void paintEvent(QPaintEvent* event) override
        {
            Q_UNUSED(event);

            QPainter painter(this);

            painter.setRenderHint(QPainter::Antialiasing, true);

            const QPalette& palette = this->palette();

            QRect backgroundRect = rect();

            if (isChecked())
            {
                painter.fillRect(backgroundRect, palette.highlight());
            }
            else if (underMouse())
            {
                painter.fillRect(backgroundRect, palette.light());
            }
            else
            {
                painter.fillRect(backgroundRect, palette.button());
            }

            painter.save();
            painter.translate(width(), 0);
            painter.rotate(90);

            QRect textRect(0, 0, height(), width());

            QColor textColor =
                isChecked()
                ? palette.highlightedText().color()
                : palette.buttonText().color();

            painter.setPen(textColor);

            QFont font = this->font();
            font.setBold(true);

            painter.setFont(font);
            painter.drawText(textRect, Qt::AlignCenter, text());
            painter.restore();
        }
    };

    class AL_UI_EXPORT SchematicEditorSidePanel : public QWidget
    {
        Q_OBJECT

    public:
        explicit SchematicEditorSidePanel(QWidget* parent = nullptr);

        int addEditor(const QString& editorId, const QString& tabTitle, QWidget* editorWidget);

        bool showEditor(const QString& editorId);
        void hideEditorPanel();

        bool isEditorPanelVisible() const;

        QString currentEditorId() const;

    signals:
        void editorChanged(const QString& editorId);

        void editorPanelVisibilityChanged(bool visible);


    private:
        void onTabButtonClicked(const QString& editorId);

        QToolButton* createTabButton(const QString& editorId, const QString& tabTitle);

        int editorIndex(const QString& editorId) const;


    private:
        QWidget* tabBarWidget_;
        QVBoxLayout* tabBarLayout_;

        QStackedWidget* editorStack_;

        QList<QToolButton*> tabButtons_;

        QHash<QString, int> editorIndexes_;
        QHash<QString, QToolButton*> editorTabButtons_;

        QString currentEditorId_;

        bool editorPanelVisible_;

        int tabBarWidth_;
        int editorWidth_;
    };
}



