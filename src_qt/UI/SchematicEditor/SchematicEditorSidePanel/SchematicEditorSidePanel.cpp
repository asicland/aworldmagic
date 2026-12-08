#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEditorSidePanel/SchematicEditorSidePanel.h>

#include <QStackedWidget>
#include <QToolButton>
#include <QStyleOptionToolButton>



namespace AL_UI
{
    SchematicEditorSidePanel::SchematicEditorSidePanel(
        QWidget* parent)
        : QWidget(parent)
        , tabBarWidget_(nullptr)
        , tabBarLayout_(nullptr)
        , editorStack_(nullptr)
        , tabButtons_()
        , editorIndexes_()
        , editorTabButtons_()
        , currentEditorId_()
        , editorPanelVisible_(false)
        , tabBarWidth_(20)
        , editorWidth_(360)
    {
        setObjectName(QStringLiteral("SchematicEditorSidePanel"));

        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

        setAttribute(Qt::WA_StyledBackground, true);

        QHBoxLayout* rootLayout = new QHBoxLayout(this);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(0);

        tabBarWidget_ = new QWidget(this);
        tabBarWidget_->setObjectName(QStringLiteral("SchematicEditorSidePanelTabBar"));
        tabBarWidget_->setFixedWidth(tabBarWidth_);
        tabBarWidget_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
        
        tabBarLayout_ = new QVBoxLayout(tabBarWidget_);
        tabBarLayout_->setContentsMargins(0, 0, 0, 0);
        tabBarLayout_->setSpacing(1);
        tabBarLayout_->addStretch(1);

        editorStack_ = new QStackedWidget(this);
        editorStack_->setObjectName(QStringLiteral("SchematicEditorSidePanelStack"));
        editorStack_->setFixedWidth(editorWidth_);
        editorStack_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
        editorStack_->hide();

        rootLayout->addWidget(editorStack_, 0);
        rootLayout->addWidget(tabBarWidget_, 0);

        setStyleSheet(
            "QWidget#SchematicEditorSidePanel {"
            "    background: palette(window);"
            "    border-left: 0px solid palette(mid);"
            "}"

            "QWidget#SchematicEditorSidePanelTabBar {"
            "    background: palette(button);"
            "    border-left: 0px solid palette(mid);"
            "}"

            "QToolButton {"
            "    background: palette(button);"
            "    border: none;"
            "    border-radius: 0px;"
            "    padding: 4px 2px;"
            "    font-weight: 400;"
            "}"

            "QToolButton:hover {"
            "    background: palette(light);"
            "}"

            "QToolButton:checked {"
            "    background: palette(highlight);"
            "    color: palette(highlighted-text);"
            "}"

            "QToolButton:pressed {"
            "    background: palette(dark);"
            "}");
    }

    int SchematicEditorSidePanel::addEditor(const QString& editorId, const QString& tabTitle, QWidget* editorWidget)
    {
        const QString normalizedId = editorId.trimmed();

        if (normalizedId.isEmpty() || editorWidget == nullptr)
        {
            return -1;
        }

        if (editorIndexes_.contains(normalizedId))
        {
            return editorIndexes_.value(normalizedId);
        }

        const int index = editorStack_->addWidget(editorWidget);

        editorIndexes_.insert(normalizedId, index);

        QToolButton* tabButton = createTabButton(normalizedId, tabTitle);

        tabButtons_.append(tabButton);

        editorTabButtons_.insert(normalizedId, tabButton);

        tabBarLayout_->insertWidget(tabBarLayout_->count() - 1, tabButton);

        if (editorIndexes_.size() == 1)
        {
            editorStack_->setCurrentIndex(index);
        }

        return index;
    }

    QToolButton* SchematicEditorSidePanel::createTabButton(const QString& editorId, const QString& tabTitle)
    {
        VerticalEditorTabButton* button = new VerticalEditorTabButton(tabBarWidget_);
        button->setObjectName(QStringLiteral("SchematicEditorTab_%1").arg(editorId));
        button->setText(tabTitle);
        button->setToolTip(tabTitle);
        button->setCheckable(true);
        button->setAutoExclusive(true);
        button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        button->setFixedWidth(tabBarWidth_);
        button->setFixedHeight(120);

        connect(
            button,
            &QToolButton::clicked,
            this,
            [this, editorId]()
            {
                onTabButtonClicked(editorId);
            });

        return button;
    }

    void SchematicEditorSidePanel::onTabButtonClicked(const QString& editorId)
    {
        showEditor(editorId);
    }

    bool SchematicEditorSidePanel::showEditor(const QString& editorId)
    {
        const QString normalizedId = editorId.trimmed();

        const int index = editorIndex(normalizedId);

        if (index < 0)
        {
            return false;
        }

        const bool visibilityChanged = !editorPanelVisible_;

        editorStack_->setCurrentIndex(index);

        QWidget* editorWidget = editorStack_->currentWidget();

        if (editorWidget != nullptr)
        {
            editorWidget->show();
        }

        editorStack_->show();
        
        editorPanelVisible_ = true;

        currentEditorId_ = normalizedId;

        QToolButton* button = editorTabButtons_.value(normalizedId, nullptr);

        if (button != nullptr)
        {
            button->setChecked(true);
        }

        if (visibilityChanged)
        {
            emit editorPanelVisibilityChanged(true);
        }

        emit editorChanged(normalizedId);

        updateGeometry();
        update();

        return true;
    }

    void SchematicEditorSidePanel::hideEditorPanel()
    {
        if (!editorPanelVisible_)
        {
            return;
        }

        editorStack_->hide();

        editorPanelVisible_ = false;

        for (QToolButton* button : tabButtons_)
        {
            if (button != nullptr)
            {
                button->setChecked(false);
            }
        }

        emit editorPanelVisibilityChanged(false);

        updateGeometry();
        update();
    }

    bool SchematicEditorSidePanel::isEditorPanelVisible() const
    {
        return editorPanelVisible_;
    }

    QString SchematicEditorSidePanel::currentEditorId() const
    {
        return currentEditorId_;
    }

    int SchematicEditorSidePanel::editorIndex(const QString& editorId) const
    {
        const auto iterator = editorIndexes_.constFind(editorId);

        if (iterator == editorIndexes_.constEnd())
        {
            return -1;
        }

        return iterator.value();
    }
}
