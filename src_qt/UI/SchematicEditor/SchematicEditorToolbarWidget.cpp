#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEditorToolbarWidget.h>



namespace AL_UI
{
    SchematicEditorToolbarWidget::SchematicEditorToolbarWidget(QWidget* parent)
        : QWidget(parent)
        , orientation_(Qt::Vertical)
        , activeTool_(SchematicToolType::Select)
        , dockArea_(NoDock)
        , dockPendingArea_(NoDock)
        , dragging_(false)
        , dockSuppressedUntilExit_(false)
        , dragOffset_(0, 0)
        , dockPendingAnchorPosition_(0, 0)
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
        , buttonLayout_(nullptr)
        , handleFrame_(nullptr)
        , panelFrame_(nullptr)
        , selectButton_(nullptr)
        , autoConnectorButton_(nullptr)
        , toggleWireButton_(nullptr)
        , toggleAllWireButton_(nullptr)
        , toggleClockWireButton_(nullptr)
        , toggleResetWireButton_(nullptr)
        , highlightClockWireButton_(nullptr)
        , highlightResetWireButton_(nullptr)
        , verilogGeneratorButton_(nullptr)
        , diagramPreferenceButton_(nullptr)
    {
        setObjectName(QStringLiteral("SchematicEditorToolbarWidget"));
        setAttribute(Qt::WA_StyledBackground, true);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        applyToolbarStyleSheet();

        buildSurfaceOnlyButtons();
        wireToolButtons();
        applyButtonCheckedState();
        rebuildLayout(Qt::Vertical);
    }

    QToolButton* SchematicEditorToolbarWidget::createSurfaceButton(const QString& text,
        const QString& toolTip,
        bool toolButton)
    {
        QToolButton* button = new QToolButton(this);
        //button->setText(text);
        button->setIcon(QIcon(text));
        button->setToolTip(toolTip);
        //button->setToolButtonStyle(Qt::ToolButtonTextOnly);
        button->setIconSize(QSize(30, 30));

        // Phase 5 toolbar rule:
        // Toolbar is UI only. It may be enabled/checked and emit toolRequested(),
        // but it must not perform selection, validation, execution, or commit.
        button->setEnabled(true);
        button->setCheckable(toolButton);
        button->setAutoExclusive(false);

        button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        button->setFixedSize(30, 30);

        return button;
    }

    void SchematicEditorToolbarWidget::buildSurfaceOnlyButtons()
    {
        //selectButton_ = createSurfaceButton(QStringLiteral("S"), QStringLiteral("Selection Mode : Selection mode."), true);
        //autoConnectorButton_ = createSurfaceButton(QStringLiteral("A"), QStringLiteral("Auto Connector : Open Auto Connector on currently selected IP block."), false);
        //toggleWireButton_ = createSurfaceButton(QStringLiteral("W"), QStringLiteral("Connection Mode : Wire connection mode."), true);
        //toggleAllWireButton_ = createSurfaceButton(QStringLiteral("WA"), QStringLiteral("Toggle Visible Wire - Toggle all Wires visibility."), false);
        //toggleClockWireButton_ = createSurfaceButton(QStringLiteral("WC"), QStringLiteral("Toggle Visible - Clock Wire : Toggle Clock Wires visibility."), false);
        //toggleResetWireButton_ = createSurfaceButton(QStringLiteral("WR"), QStringLiteral("Toggle Visible - Reset Wire : Toggle Reset Wires visibility."), false);
        //highlightClockWireButton_ = createSurfaceButton(QStringLiteral("HC"), QStringLiteral("Highlight Clock Wire : Highlight Clock Wires."), true);
        //highlightResetWireButton_ = createSurfaceButton(QStringLiteral("HR"), QStringLiteral("Highlight Reset Wire : Highlight Reset Wires."), true);
        //verilogGeneratorButton_ = createSurfaceButton(QStringLiteral("V"), QStringLiteral("Verilog Generator : Generate Top Verilog file by using currently opened Design."), false);

        selectButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Selection.png"), QStringLiteral("Selection Mode : Selection mode."), true);
        autoConnectorButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_AutoConnector.png"), QStringLiteral("Auto Connector : Open Auto Connector on currently selected IP block."), false);
        toggleWireButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Visibility.png"), QStringLiteral("Toggle Visible Wire : Toggle Wires visibility."), true);
        toggleAllWireButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Visibility_Off.png"), QStringLiteral("Toggle All Visible Wire - Toggle all Wires visibility."), false);
        toggleClockWireButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Visibility_Clock_Off.png"), QStringLiteral("Toggle Visible - Clock Wire : Toggle Clock Wires visibility."), false);
        toggleResetWireButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Visibility_Reset_Off.png"), QStringLiteral("Toggle Visible - Reset Wire : Toggle Reset Wires visibility."), false);
        highlightClockWireButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Highlight_Clock.png"), QStringLiteral("Highlight Clock Wire : Highlight Clock Wires."), true);
        highlightResetWireButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Highlight_Reset.png"), QStringLiteral("Highlight Reset Wire : Highlight Reset Wires."), true);
        verilogGeneratorButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_VerilogGenerator.png"), QStringLiteral("Verilog Generator : Generate Top Verilog file by using currently opened Design."), false);
        diagramPreferenceButton_ = createSurfaceButton(QString(":/resources/Res/Diagram_Preference.png"), QStringLiteral("Preference : Open Design Diagram preference window."), false);

        //qInfo() << "PHASE7B_TOOLBAR_SEMANTICS_AUDITED"
        //    << "toolCount=7"
        //    << "sourceModified=false";
        //qInfo("PHASE7B_WIRE_CONTROL_SEMANTICS_READY "
        //    "W=clicked-wire-visibility "
        //    "WA=all-wire-visibility-toggle "
        //    "WC=clock-wire-visibility-filter "
        //    "WR=visibility-reset "
        //    "HC=clock-highlight-deferred-aware "
        //    "HR=highlight-reset "
        //    "V=generate-verilog-signal-log "
        //    "connectionRecordMutation=false "
        //    "designGraphEdgeMutation=false");
        //qInfo("PHASE7B_TOOL_W_SEMANTICS_CONFIRMED meaning=clicked-focused-wire-visibility-toggle");
        //qInfo("PHASE7B_TOOL_WA_SEMANTICS_CONFIRMED meaning=all-wire-visibility-toggle");
        //qInfo("PHASE7B_TOOL_WR_SEMANTICS_CONFIRMED meaning=all-wire-visibility-reset");
        //qInfo("PHASE7B_TOOL_HC_SEMANTICS_CONFIRMED meaning=clock-wire-highlight-positive-case-deferred-aware");
        //qInfo("PHASE7B_TOOL_HR_SEMANTICS_CONFIRMED meaning=wire-highlight-reset-not-selection-reset");
        //qInfo("PHASE7B_TOOL_V_SEMANTICS_CONFIRMED meaning=generate-verilog-signal-log");

        const QString buttonStyle = buttonStyleSheet();

        selectButton_->setStyleSheet(buttonStyle);
        autoConnectorButton_->setStyleSheet(buttonStyle);
        toggleWireButton_->setStyleSheet(buttonStyle);
        toggleAllWireButton_->setStyleSheet(buttonStyle);
        toggleClockWireButton_->setStyleSheet(buttonStyle);
        toggleResetWireButton_->setStyleSheet(buttonStyle);
        highlightClockWireButton_->setStyleSheet(buttonStyle);
        highlightResetWireButton_->setStyleSheet(buttonStyle);
        verilogGeneratorButton_->setStyleSheet(buttonStyle);
        diagramPreferenceButton_->setStyleSheet(buttonStyle);
    }

    void SchematicEditorToolbarWidget::setDesignDiagramColorProfile(
        const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;
        applyToolbarStyleSheet();
        applyButtonCheckedState();
        update();
    }

    QString SchematicEditorToolbarWidget::buttonStyleSheet() const
    {
        //return QString(
        //    "QToolButton {"
        //    "  background: #f2f0ec;"
        //    "  color: #333333;"
        //    "  border: 1px solid #b8b2a8;"
        //    "  border-radius: 4px;"
        //    "  padding: 0px;"
        //    "  font-size: 13px;"
        //    "  font-weight: 600;"
        //    "}"
        //    "QToolButton:hover {"
        //    "  background: #ffffff;"
        //    "  border: 1px solid #7f9fca;"
        //    "}"
        //    "QToolButton:checked {"
        //    "  background: #dcecff;"
        //    "  color: #0a3d78;"
        //    "  border: 2px solid #2b75c9;"
        //    "}"
        //    "QToolButton:disabled {"
        //    "  background: #f2f0ec;"
        //    "  color: #a8a59f;"
        //    "  border: 1px solid #d6d1c9;"
        //    "}");

        return QString(
            "QToolButton {"
            "  background: #444444;"
            "  color: #333333;"
            "  border: 0px solid #000000;"
            "  border-radius: 0px;"
            "  padding: 0px;"
            "  margine: 0px;"
            "}"
            "QToolButton:hover {"
            "  background: #888888;"
            "  border: 0px solid #000000;"
            "}"
            "QToolButton:checked {"
            "  background: #111111;"
            "  color: #000000;"
            "  border: 0px solid #000000;"
            "}"
            "QToolButton:disabled {"
            "  background: #444444;"
            "  color: #333333;"
            "  border: 0px solid #000000;"
            "}");
    }

    void SchematicEditorToolbarWidget::applyToolbarStyleSheet()
    {
        const QString toolboxColor = colorProfile_.toolboxBackground.name();
        const QString toolboxPanelColor = colorProfile_.toolboxPanelBackground.name();

        setStyleSheet(QString(
            "#SchematicEditorToolbarWidget {"
            "  background: %1;"
            "  border: 1px solid #15191d;"
            "  border-radius: 4px;"
            "}").arg(toolboxColor));

        if (handleFrame_ != nullptr)
        {
            handleFrame_->setStyleSheet(QString(
                "#SchematicEditorToolbarHandle {"
                "  background: %1;"
                "  border-top-left-radius: 3px;"
                "  border-top-right-radius: 3px;"
                "  border-bottom: 1px solid #6a737d;"
                "}"
                "QFrame#SchematicEditorToolbarGripLine {"
                "  background: #d7dce1;"
                "  border: none;"
                "}").arg(toolboxPanelColor));
        }

        if (panelFrame_ != nullptr)
        {
            panelFrame_->setStyleSheet(QString(
                "#SchematicEditorToolbarPanel {"
                "  background: %1;"
                "  border: none;"
                "  border-bottom-left-radius: 3px;"
                "  border-bottom-right-radius: 3px;"
                "}").arg(toolboxPanelColor));
        }
    }

    void SchematicEditorToolbarWidget::wireToolButtons()
    {
        connect(selectButton_, &QToolButton::clicked, this, [this]() {
            emit toolRequested(SchematicToolType::Select);
            });

        connect(autoConnectorButton_, &QToolButton::clicked, this, [this]() {
            emit requestOpenAutoConnectorDialog();
            });

        connect(toggleWireButton_, &QToolButton::clicked, this, [this]() {
            emit toolRequested(SchematicToolType::ToggleWire);
            });

        connect(toggleAllWireButton_, &QToolButton::clicked, this, [this]() {
            emit requestToggleAllWireVisibility();
            });

        connect(toggleClockWireButton_, &QToolButton::clicked, this, [this]() {
            emit requestToggleWireVisibilityByTag(SchematicWireTag::Clock);
            });

        connect(toggleResetWireButton_, &QToolButton::clicked, this, [this]() {
            emit requestToggleWireVisibilityByTag(SchematicWireTag::Reset);
            });

        connect(highlightClockWireButton_, &QToolButton::clicked, this, [this](bool checked) {
            emit requestSetWireHighlight(SchematicWireTag::Clock, checked);
            });

        connect(highlightResetWireButton_, &QToolButton::clicked, this, [this](bool checked) {
            emit requestSetWireHighlight(SchematicWireTag::Reset, checked);
            });

        connect(verilogGeneratorButton_, &QToolButton::clicked, this, [this]() {
            emit requestGenerateVerilog();
            });

        connect(diagramPreferenceButton_, &QToolButton::clicked, this, [this]() {
            emit requestOpenPreference();
            });
    }

    void SchematicEditorToolbarWidget::setActiveTool(SchematicToolType tool)
    {
        if (activeTool_ == tool)
        {
            applyButtonCheckedState();

            return;
        }

        activeTool_ = tool;

        applyButtonCheckedState();
    }

    SchematicToolType SchematicEditorToolbarWidget::activeTool() const
    {
        return activeTool_;
    }

    void SchematicEditorToolbarWidget::setDockArea(DockArea area)
    {
        if (dockArea_ == area)
        {
            return;
        }

        dockArea_ = area;
        dockPendingArea_ = NoDock;
        dragging_ = false;
        dockSuppressedUntilExit_ = false;

        rebuildLayout(orientation_);
    }

    SchematicEditorToolbarWidget::DockArea SchematicEditorToolbarWidget::dockArea() const
    {
        return dockArea_;
    }

    void SchematicEditorToolbarWidget::beginFloatingDragAtGlobalPosition(const QPoint& globalPosition)
    {
        if (dockArea_ != NoDock || parentWidget() == nullptr)
        {
            return;
        }

        dragging_ = true;
        dockPendingArea_ = NoDock;
        dockSuppressedUntilExit_ = true;
        dragOffset_ = QPoint(width() / 2, qMin(10, qMax(0, height() / 2)));

        move(clampedPositionInParent(parentWidget()->mapFromGlobal(globalPosition) - dragOffset_));
        raise();
        show();
        grabMouse();
    }

    void SchematicEditorToolbarWidget::applyButtonCheckedState()
    {
        if (selectButton_ != nullptr)
        {
            selectButton_->setChecked(activeTool_ == SchematicToolType::Select);
        }

        if (toggleWireButton_ != nullptr)
        {
            toggleWireButton_->setChecked(activeTool_ == SchematicToolType::ToggleWire);
        }
    }

    void SchematicEditorToolbarWidget::clearCurrentLayout()
    {
        QLayout* oldLayout = layout();

        if (oldLayout == nullptr)
        {
            return;
        }

        QLayoutItem* item = nullptr;

        while ((item = oldLayout->takeAt(0)) != nullptr)
        {
            if (item->widget() != nullptr)
            {
                item->widget()->setParent(this);
            }

            delete item;
        }

        delete oldLayout;

        buttonLayout_ = nullptr;
        handleFrame_ = nullptr;
        panelFrame_ = nullptr;
    }

    void SchematicEditorToolbarWidget::setToolStripOrientation(Qt::Orientation orientation)
    {
        if (orientation_ == orientation)
        {
            return;
        }

        orientation_ = orientation;

        rebuildLayout(orientation_);
    }

    void SchematicEditorToolbarWidget::rebuildLayout(Qt::Orientation orientation)
    {
        clearCurrentLayout();

        const bool dockMode = (dockArea_ != NoDock);
        const bool horizontalButtons = (orientation == Qt::Horizontal);
        const bool horizontalDockBar = dockMode && horizontalButtons;

        handleFrame_ = new QFrame(this);
        handleFrame_->setObjectName(QStringLiteral("SchematicEditorToolbarHandle"));
        handleFrame_->setAttribute(Qt::WA_StyledBackground, true);
        handleFrame_->installEventFilter(this);

        applyToolbarStyleSheet();

        QBoxLayout* handleLayout =
            new QBoxLayout(
                horizontalDockBar ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom,
                handleFrame_);

        handleLayout->setContentsMargins(horizontalDockBar ? 5 : 0,
            horizontalDockBar ? 0 : 5,
            horizontalDockBar ? 5 : 0,
            horizontalDockBar ? 0 : 5);

        handleLayout->setSpacing(4);
        handleLayout->addStretch(1);

        for (int lineIndex = 0; lineIndex < 2; ++lineIndex)
        {
            QFrame* gripLine = new QFrame(handleFrame_);
            gripLine->setObjectName(QStringLiteral("SchematicEditorToolbarGripLine"));

            if (horizontalDockBar)
            {
                gripLine->setFixedSize(1, 14);
                handleLayout->addWidget(gripLine, 0, Qt::AlignVCenter);
            }
            else
            {
                gripLine->setFixedSize(14, 1);
                handleLayout->addWidget(gripLine, 0, Qt::AlignHCenter);
            }
        }

        handleLayout->addStretch(1);

        panelFrame_ = new QFrame(this);
        panelFrame_->setObjectName(QStringLiteral("SchematicEditorToolbarPanel"));
        panelFrame_->setAttribute(Qt::WA_StyledBackground, true);
        panelFrame_->installEventFilter(this);

        applyToolbarStyleSheet();

        QBoxLayout* panelLayout = nullptr;

        if (horizontalDockBar)
        {
            buttonLayout_ = new QBoxLayout(QBoxLayout::LeftToRight, this);
        }
        else
        {
            buttonLayout_ = new QBoxLayout(QBoxLayout::TopToBottom, this);
        }

        if (horizontalButtons)
        {
            panelLayout = new QBoxLayout(QBoxLayout::LeftToRight, panelFrame_);

            setSizePolicy(dockMode ? QSizePolicy::Expanding : QSizePolicy::Fixed, dockMode ? QSizePolicy::Fixed : QSizePolicy::Fixed);
            setMinimumHeight(44);
            setMinimumWidth(0);
        }
        else
        {
            panelLayout = new QBoxLayout(QBoxLayout::TopToBottom, panelFrame_);

            setSizePolicy(dockMode ? QSizePolicy::Fixed : QSizePolicy::Fixed, dockMode ? QSizePolicy::Expanding : QSizePolicy::Fixed);
            setMinimumWidth(44);
            setMinimumHeight(0);
        }

        if (horizontalDockBar)
        {
            handleFrame_->setFixedWidth(20);
            handleFrame_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
        }
        else
        {
            handleFrame_->setFixedHeight(20);
            handleFrame_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        }

        panelFrame_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        panelLayout->setContentsMargins(6, 6, 6, 6);
        panelLayout->setSpacing(5);

        panelLayout->addWidget(selectButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(autoConnectorButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(toggleWireButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(toggleAllWireButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(toggleClockWireButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(toggleResetWireButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(highlightClockWireButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(highlightResetWireButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(verilogGeneratorButton_, 0, Qt::AlignTop | Qt::AlignLeft);
        panelLayout->addWidget(diagramPreferenceButton_, 0, Qt::AlignTop | Qt::AlignLeft);

        panelLayout->addStretch(1);

        buttonLayout_->setContentsMargins(0, 0, 0, 0);
        buttonLayout_->setSpacing(0);
        buttonLayout_->addWidget(handleFrame_);

        if (dockMode)
        {
            buttonLayout_->addWidget(panelFrame_, 1);
        }
        else
        {
            buttonLayout_->addWidget(panelFrame_, 0, Qt::AlignTop | Qt::AlignLeft);
        }

        setLayout(buttonLayout_);

        applyButtonCheckedState();
        updateGeometry();
        update();
    }

    bool SchematicEditorToolbarWidget::eventFilter(QObject* watched, QEvent* event)
    {
        if (watched == handleFrame_ || watched == panelFrame_)
        {
            if (event->type() == QEvent::MouseButtonPress)
            {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

                if (dockArea_ != NoDock)
                {
                    if (watched == handleFrame_ && mouseEvent->button() == Qt::LeftButton)
                    {
                        //emit undockRequested(dockArea_, mouseEvent->globalPos()); // NOTE : Deprecated after QT6
                        emit undockRequested(dockArea_, mouseEvent->globalPosition().toPoint());

                        mouseEvent->accept();

                        return true;
                    }

                    return QWidget::eventFilter(watched, event);
                }

                QWidget* watchedWidget = qobject_cast<QWidget*>(watched);

                beginDragFromToolbarPosition(mouseEvent, watchedWidget->mapTo(this, mouseEvent->pos()));

                return dragging_;
            }

            if (event->type() == QEvent::MouseMove)
            {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

                updateDragPosition(mouseEvent);

                return dragging_;
            }

            if (event->type() == QEvent::MouseButtonRelease)
            {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

                const bool wasDragging = dragging_;

                endDrag(mouseEvent);

                return wasDragging;
            }
        }

        return QWidget::eventFilter(watched, event);
    }

    void SchematicEditorToolbarWidget::mousePressEvent(QMouseEvent* event)
    {
        beginDragFromToolbarPosition(event, event->pos());

        if (!dragging_)
        {
            QWidget::mousePressEvent(event);
        }
    }

    void SchematicEditorToolbarWidget::mouseMoveEvent(QMouseEvent* event)
    {
        updateDragPosition(event);

        if (!dragging_)
        {
            QWidget::mouseMoveEvent(event);
        }
    }

    void SchematicEditorToolbarWidget::mouseReleaseEvent(QMouseEvent* event)
    {
        const bool wasDragging = dragging_;

        endDrag(event);

        if (!wasDragging)
        {
            QWidget::mouseReleaseEvent(event);
        }
    }

    bool SchematicEditorToolbarWidget::isToolbarButtonAt(const QPoint& position) const
    {
        QWidget* child = childAt(position);

        while (child != nullptr && child != this)
        {
            if (qobject_cast<QToolButton*>(child) != nullptr)
            {
                return true;
            }

            child = child->parentWidget();
        }

        return false;
    }

    void SchematicEditorToolbarWidget::beginDragFromToolbarPosition(QMouseEvent* event, const QPoint& toolbarPosition)
    {
        if (dockArea_ != NoDock ||
            event == nullptr ||
            event->button() != Qt::LeftButton ||
            isToolbarButtonAt(toolbarPosition))
        {
            dragging_ = false;

            return;
        }

        QWidget* parent = parentWidget();

        if (parent == nullptr)
        {
            dragging_ = false;

            return;
        }

        dragging_ = true;
        dockPendingArea_ = NoDock;
        dockSuppressedUntilExit_ = false;
        //dragOffset_ = parent->mapFromGlobal(event->globalPos()) - pos(); // NOTE : Deprecated after QT6
        dragOffset_ = parent->mapFromGlobal(event->globalPosition().toPoint()) - pos();

        event->accept();
    }

    void SchematicEditorToolbarWidget::updateDragPosition(QMouseEvent* event)
    {
        if (!dragging_ || event == nullptr || (event->buttons() & Qt::LeftButton) == 0)
        {
            return;
        }

        QWidget* parent = parentWidget();

        if (parent == nullptr)
        {
            return;
        }

        //QPoint newPos = parent->mapFromGlobal(event->globalPos()) - dragOffset_; // NOTE : Deprecated after QT6
        QPoint newPos = parent->mapFromGlobal(event->globalPosition().toPoint()) - dragOffset_;
        newPos = clampedPositionInParent(newPos);

        move(newPos);
        raise();

        const DockArea requestedDockArea = dockAreaForPosition(newPos);

        if (requestedDockArea == NoDock)
        {
            dockPendingArea_ = NoDock;
            dockSuppressedUntilExit_ = false;
        }
        else if (!dockSuppressedUntilExit_)
        {
            dockPendingArea_ = requestedDockArea;
            dockPendingAnchorPosition_ = newPos;
        }

        event->accept();
    }

    void SchematicEditorToolbarWidget::endDrag(QMouseEvent* event)
    {
        if (!dragging_)
        {
            return;
        }

        dragging_ = false;

        const DockArea requestedDockArea = dockPendingArea_;
        const QPoint dockAnchorPosition = dockPendingAnchorPosition_;

        dockPendingArea_ = NoDock;
        dockSuppressedUntilExit_ = false;

        if (mouseGrabber() == this)
        {
            releaseMouse();
        }

        if (event != nullptr)
        {
            event->accept();
        }

        if (requestedDockArea != NoDock)
        {
            emit dockRequested(requestedDockArea, dockAnchorPosition);
        }
    }

    QPoint SchematicEditorToolbarWidget::clampedPositionInParent(const QPoint& position) const
    {
        QWidget* parent = parentWidget();

        if (parent == nullptr)
        {
            return position;
        }

        const QRect bounds = parent->rect();

        QPoint clampedPosition = position;

        const int maxX = qMax(bounds.left(), bounds.right() - width());
        const int maxY = qMax(bounds.top(), bounds.bottom() - height());

        clampedPosition.setX(qMax(bounds.left(), qMin(maxX, clampedPosition.x())));
        clampedPosition.setY(qMax(bounds.top(), qMin(maxY, clampedPosition.y())));

        return clampedPosition;
    }

    SchematicEditorToolbarWidget::DockArea SchematicEditorToolbarWidget::dockAreaForPosition(const QPoint& position) const
    {
        if (dockArea_ != NoDock || parentWidget() == nullptr)
        {
            return NoDock;
        }

        const QRect bounds = parentWidget()->rect();
        const QRect toolbarRect(position, size());

        const int dockZoneSize = 8;

        if (toolbarRect.top() <= bounds.top() + dockZoneSize)
        {
            return DockTop;
        }

        if (toolbarRect.bottom() >= bounds.bottom() - dockZoneSize)
        {
            return DockBottom;
        }

        if (toolbarRect.left() <= bounds.left() + dockZoneSize)
        {
            return DockLeft;
        }

        if (toolbarRect.right() >= bounds.right() - dockZoneSize)
        {
            return DockRight;
        }

        return NoDock;
    }
}
