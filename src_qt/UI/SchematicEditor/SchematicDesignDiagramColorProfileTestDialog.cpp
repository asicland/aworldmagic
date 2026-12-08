#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfileTestDialog.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfileStore.h>
#include <UI/SchematicEditor/SchematicEditorWidget.h>



namespace AL_UI
{
    namespace
    {
        QString colorText(const QColor& color)
        {
            return color.name().toUpper();
        }

        QString swatchStyle(const QColor& color)
        {
            return QStringLiteral("QPushButton { background-color: %1; min-width: 56px; }").arg(colorText(color));
        }
    }

    SchematicDesignDiagramColorProfileTestDialog::SchematicDesignDiagramColorProfileTestDialog(
        SchematicEditorWidget* editor,
        QWidget* parent)
        : QDialog(parent)
        , editor_(editor)
        , profile_(editor != nullptr ? editor->designDiagramColorProfile() : SchematicDesignDiagramColorProfile::defaultProfile())
    {
        setWindowTitle(QStringLiteral("Color Profile"));
        resize(560, 720);
        buildUi();
        refreshUi();
    }

    void SchematicDesignDiagramColorProfileTestDialog::applyProfile()
    {
        if (editor_ != nullptr)
        {
            editor_->setDesignDiagramColorProfile(profile_);
        }
    }

    void SchematicDesignDiagramColorProfileTestDialog::saveProfile()
    {
        if (SchematicDesignDiagramColorProfileStore::save(profile_))
        {
            QMessageBox::information(this, QStringLiteral("Color Profile"), QStringLiteral("Profile saved:\n%1").arg(SchematicDesignDiagramColorProfileStore::profileFilePath()));
        }
        else
        {
            QMessageBox::warning(this, QStringLiteral("Color Profile"), QStringLiteral("Failed to save profile."));
        }
    }

    void SchematicDesignDiagramColorProfileTestDialog::loadProfile()
    {
        profile_ = SchematicDesignDiagramColorProfileStore::loadOrDefault();

        refreshUi();
        applyProfile();
    }

    void SchematicDesignDiagramColorProfileTestDialog::resetDefaultProfile()
    {
        profile_ = SchematicDesignDiagramColorProfile::defaultProfile();

        refreshUi();
        applyProfile();
    }

    void SchematicDesignDiagramColorProfileTestDialog::buildUi()
    {
        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);

        QWidget* content = new QWidget(scrollArea);
        QVBoxLayout* contentLayout = new QVBoxLayout(content);

        addSection(
            contentLayout,
            QStringLiteral("Background"),
            {
                qMakePair(EditorBackground, QStringLiteral("editorBackground")),
                qMakePair(ToolboxBackground, QStringLiteral("toolboxBackground"))
            });

        addSection(
            contentLayout,
            QStringLiteral("Block / IO Background"),
            {
                qMakePair(BlockBackground, QStringLiteral("blockBackground")),
                qMakePair(IoMasterBackground, QStringLiteral("ioMasterBackground")),
                qMakePair(IoSlaveBackground, QStringLiteral("ioSlaveBackground")),
                qMakePair(IoSystemBackground, QStringLiteral("ioSystemBackground"))
            });

        addSection(
            contentLayout,
            QStringLiteral("Outline / Wire"),
            {
                qMakePair(BlockOutline, QStringLiteral("blockOutline")),
                qMakePair(IoOutline, QStringLiteral("ioOutline")),
                qMakePair(WireOutline, QStringLiteral("wireOutline"))
            });

        addSection(
            contentLayout,
            QStringLiteral("Labels"),
            {
                qMakePair(BlockLabel, QStringLiteral("blockLabel")),
                qMakePair(IoLabel, QStringLiteral("ioLabel"))
            });

        addSection(
            contentLayout,
            QStringLiteral("Highlight"),
            {
                qMakePair(BlockHighlightOutline, QStringLiteral("blockHighlightOutline")),
                qMakePair(IoHighlightOutline, QStringLiteral("ioHighlightOutline")),
                qMakePair(WireHighlightOutline, QStringLiteral("wireHighlightOutline")),
                qMakePair(WireClockHighlightOutline, QStringLiteral("wireClockHighlightOutline")),
                qMakePair(WireResetHighlightOutline, QStringLiteral("wireResetHighlightOutline"))
            });

        addSection(
            contentLayout,
            QStringLiteral("Error"),
            {
                qMakePair(ErrorBlockBackground, QStringLiteral("errorBlockBackground")),
                qMakePair(ErrorIoBackground, QStringLiteral("errorIoBackground")),
                qMakePair(ErrorWireOutline, QStringLiteral("errorWireOutline"))
            });

        contentLayout->addStretch();

        scrollArea->setWidget(content);

        mainLayout->addWidget(scrollArea);

        QHBoxLayout* buttonLayout = new QHBoxLayout();
        QPushButton* applyButton = new QPushButton(QStringLiteral("Apply"), this);
        QPushButton* saveButton = new QPushButton(QStringLiteral("Save Profile"), this);
        QPushButton* loadButton = new QPushButton(QStringLiteral("Load Profile"), this);
        QPushButton* resetButton = new QPushButton(QStringLiteral("Reset Default"), this);
        QPushButton* closeButton = new QPushButton(QStringLiteral("Close"), this);

        buttonLayout->addWidget(applyButton);
        buttonLayout->addWidget(saveButton);
        buttonLayout->addWidget(loadButton);
        buttonLayout->addWidget(resetButton);
        buttonLayout->addStretch();
        buttonLayout->addWidget(closeButton);

        mainLayout->addLayout(buttonLayout);

        connect(applyButton, SIGNAL(clicked()), this, SLOT(applyProfile()));
        connect(saveButton, SIGNAL(clicked()), this, SLOT(saveProfile()));
        connect(loadButton, SIGNAL(clicked()), this, SLOT(loadProfile()));
        connect(resetButton, SIGNAL(clicked()), this, SLOT(resetDefaultProfile()));
        connect(closeButton, SIGNAL(clicked()), this, SLOT(close()));
    }

    void SchematicDesignDiagramColorProfileTestDialog::addSection(
        QVBoxLayout* layout,
        const QString& title,
        const QVector<QPair<ColorField, QString>>& fields)
    {
        QGroupBox* group = new QGroupBox(title, this);

        QFormLayout* form = new QFormLayout(group);

        for (const QPair<ColorField, QString>& field : fields)
        {
            QWidget* rowWidget = new QWidget(group);

            QHBoxLayout* row = new QHBoxLayout(rowWidget);
            row->setContentsMargins(0, 0, 0, 0);

            QLabel* valueLabel = new QLabel(rowWidget);

            QPushButton* changeButton = new QPushButton(QStringLiteral("Change"), rowWidget);

            QPushButton* swatchButton = new QPushButton(rowWidget);
            swatchButton->setEnabled(false);

            row->addWidget(valueLabel);
            row->addWidget(swatchButton);
            row->addWidget(changeButton);

            ColorEntry entry = { field.first, field.second, valueLabel, swatchButton };

            entries_.append(entry);

            connect(changeButton, &QPushButton::clicked, this, [this, field]() {chooseColor(field.first);});

            form->addRow(field.second, rowWidget);
        }

        layout->addWidget(group);
    }

    void SchematicDesignDiagramColorProfileTestDialog::chooseColor(ColorField field)
    {
        const QColor selected = QColorDialog::getColor(colorForField(field), this, fieldName(field));

        if (selected.isValid())
        {
            setColorForField(field, selected);
            refreshUi();
        }
    }

    void SchematicDesignDiagramColorProfileTestDialog::refreshUi()
    {
        for (ColorEntry& entry : entries_)
        {
            const QColor color = colorForField(entry.field);

            entry.valueLabel->setText(colorText(color));
            entry.changeButton->setStyleSheet(swatchStyle(color));
        }
    }

    QColor SchematicDesignDiagramColorProfileTestDialog::colorForField(ColorField field) const
    {
        switch (field)
        {
        case EditorBackground:
            return profile_.editorBackground;
        case ToolboxBackground:
            return profile_.toolboxBackground;
        case BlockBackground:
            return profile_.blockBackground;
        case IoMasterBackground:
            return profile_.ioMasterBackground;
        case IoSlaveBackground:
            return profile_.ioSlaveBackground;
        case IoSystemBackground:
            return profile_.ioSystemBackground;
        case BlockOutline:
            return profile_.blockOutline;
        case IoOutline:
            return profile_.ioOutline;
        case WireOutline:
            return profile_.wireOutline;
        case BlockLabel:
            return profile_.blockLabel;
        case IoLabel:
            return profile_.ioLabel;
        case BlockHighlightOutline:
            return profile_.blockHighlightOutline;
        case IoHighlightOutline:
            return profile_.ioHighlightOutline;
        case WireHighlightOutline:
            return profile_.wireHighlightOutline;
        case WireClockHighlightOutline:
            return profile_.wireClockHighlightOutline;
        case WireResetHighlightOutline:
            return profile_.wireResetHighlightOutline;
        case ErrorBlockBackground:
            return profile_.errorBlockBackground;
        case ErrorIoBackground:
            return profile_.errorIoBackground;
        case ErrorWireOutline:
            return profile_.errorWireOutline;
        }

        return QColor();
    }

    void SchematicDesignDiagramColorProfileTestDialog::setColorForField(ColorField field, const QColor& color)
    {
        switch (field)
        {
        case EditorBackground:
            profile_.editorBackground = color;
            break;
        case ToolboxBackground:
            profile_.toolboxBackground = color;
            profile_.toolboxPanelBackground = color;
            break;
        case BlockBackground:
            profile_.blockBackground = color;
            profile_.topIoBlockBackground = color;
            break;
        case IoMasterBackground:
            profile_.ioMasterBackground = color;
            break;
        case IoSlaveBackground:
            profile_.ioSlaveBackground = color;
            break;
        case IoSystemBackground:
            profile_.ioSystemBackground = color;
            break;
        case BlockOutline:
            profile_.blockOutline = color;
            profile_.topIoBlockOutline = color;
            break;
        case IoOutline:
            profile_.ioOutline = color;
            profile_.ioSlaveOutline = color;
            profile_.ioSystemOutline = color;
            break;
        case WireOutline:
            profile_.wireOutline = color;
            break;
        case BlockLabel:
            profile_.blockLabel = color;
            break;
        case IoLabel:
            profile_.ioLabel = color;
            break;
        case BlockHighlightOutline:
            profile_.blockHighlightOutline = color;
            break;
        case IoHighlightOutline:
            profile_.ioHighlightOutline = color;
            break;
        case WireHighlightOutline:
            profile_.wireHighlightOutline = color;
            break;
        case WireClockHighlightOutline:
            profile_.wireClockHighlightOutline = color;
            break;
        case WireResetHighlightOutline:
            profile_.wireResetHighlightOutline = color;
            break;
        case ErrorBlockBackground:
            profile_.errorBlockBackground = color;
            break;
        case ErrorIoBackground:
            profile_.errorIoBackground = color;
            break;
        case ErrorWireOutline:
            profile_.errorWireOutline = color;
            break;
        }
    }

    QString SchematicDesignDiagramColorProfileTestDialog::fieldName(ColorField field) const
    {
        for (const ColorEntry& entry : entries_)
        {
            if (entry.field == field)
            {
                return entry.label;
            }
        }

        return QStringLiteral("Color");
    }
}