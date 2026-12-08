#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicComponentInstanceEditor/SchematicComponentInstanceEditor.h>



namespace AL_UI
{
    SchematicComponentInstanceEditor::SchematicComponentInstanceEditor(QWidget* parent)
        : QWidget(parent)
        , componentInstance_()
        , component_()
        , componentInstanceId_()
        , titleLabel_(nullptr)
        , instanceIdLabel_(nullptr)
        , instanceNameEdit_(nullptr)
        , parameterTable_(nullptr)
        , closeButton_(nullptr)
        , updatingParameterTable_(false)
        , parameterNamesByValueId_()
        , parameterValueIdsByName_()
    {
        setObjectName("SchematicComponentInstanceEditor");
        setAttribute(Qt::WA_StyledBackground, true);

        setMinimumWidth(320);
        setMaximumWidth(600);

        setupUi();

        connect(closeButton_, &QPushButton::clicked, this, &SchematicComponentInstanceEditor::onCloseClicked);
        connect(parameterTable_, &QTableWidget::itemChanged, this, &SchematicComponentInstanceEditor::onParameterItemChanged);

        clearComponentInstance();
    }

    void SchematicComponentInstanceEditor::setupUi()
    {
        auto* rootLayout = new QVBoxLayout(this);

        rootLayout->setContentsMargins(12, 12, 12, 12);
        rootLayout->setSpacing(10);

        auto* headerLayout = new QHBoxLayout();

        titleLabel_ = new QLabel(tr("Component Instance"), this);
        titleLabel_->setObjectName("titleLabel");

        closeButton_ = new QPushButton(tr("×"), this);
        closeButton_->setObjectName("closeButton");
        closeButton_->setFixedSize(28, 28);

        headerLayout->addWidget(titleLabel_);
        headerLayout->addStretch();
        headerLayout->addWidget(closeButton_);

        rootLayout->addLayout(headerLayout);

        auto* separator = new QFrame(this);

        separator->setFrameShape(QFrame::HLine);
        separator->setFrameShadow(QFrame::Sunken);

        rootLayout->addWidget(separator);

        auto* instanceIdTitle = new QLabel(tr("Instance ID"), this);

        rootLayout->addWidget(instanceIdTitle);

        instanceIdLabel_ = new QLabel(this);
        instanceIdLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        rootLayout->addWidget(instanceIdLabel_);

        auto* instanceNameTitle = new QLabel(tr("Instance Name"), this);

        rootLayout->addWidget(instanceNameTitle);

        instanceNameEdit_ = new QLineEdit(this);
        instanceNameEdit_->setReadOnly(true);

        rootLayout->addWidget(instanceNameEdit_);

        auto* parameterTitle = new QLabel(tr("Parameters"), this);

        rootLayout->addWidget(parameterTitle);

        parameterTable_ = new QTableWidget(this);
        parameterTable_->setColumnCount(3);
        parameterTable_->setHorizontalHeaderLabels(
            {
                tr("Parameter"),
                tr("Value"),
                tr("Type")
            });

        parameterTable_->setColumnWidth(0, 150);
        parameterTable_->setColumnWidth(1, 100);
        parameterTable_->setColumnWidth(2, 60);
        parameterTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
        parameterTable_->setSelectionMode(QAbstractItemView::SingleSelection);
        parameterTable_->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
        parameterTable_->setAlternatingRowColors(true);

        QHeaderView* parameterHeader = parameterTable_->horizontalHeader();
        parameterHeader->setSectionResizeMode(0, QHeaderView::Interactive);
        parameterHeader->setSectionResizeMode(1, QHeaderView::Interactive);
        parameterHeader->setSectionResizeMode(2, QHeaderView::Interactive);
        parameterHeader->setSectionsMovable(false);
        parameterHeader->setStretchLastSection(false);

        rootLayout->addWidget(parameterTable_, 1);

        setStyleSheet(
            "QWidget#SchematicComponentInstanceEditor {"
            "    background: palette(window);"
            "    border: 1px solid palette(mid);"
            "}"

            "QLabel#titleLabel {"
            "    font-size: 12px;"
            "    font-weight: bold;"
            "}"

            "QPushButton#closeButton {"
            "    font-size: 18px;"
            "}"

            "QTableWidget {"
            "    gridline-color: palette(mid);"
            "}");
    }

    void SchematicComponentInstanceEditor::setComponentInstance(
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance,
            QSharedPointer<const AL_IPXACTModels::Component> component)
    {
        componentInstance_ = componentInstance;
        component_ = component;

        componentInstanceId_.clear();

        if (!componentInstance_.isNull())
        {
            componentInstanceId_ = componentInstance_->getInstanceName().trimmed();
        }

        updateUi();
    }

    void SchematicComponentInstanceEditor::clearComponentInstance()
    {
        componentInstance_.clear();
        component_.clear();
        componentInstanceId_.clear();

        parameterNamesByValueId_.clear();
        parameterValueIdsByName_.clear();

        if (instanceIdLabel_ != nullptr)
        {
            instanceIdLabel_->clear();
        }

        if (instanceNameEdit_ != nullptr)
        {
            instanceNameEdit_->clear();
        }

        if (parameterTable_ != nullptr)
        {
            QSignalBlocker blocker(parameterTable_);

            parameterTable_->clearContents();
            parameterTable_->setRowCount(0);
        }
    }

    void SchematicComponentInstanceEditor::updateUi()
    {
        if (componentInstance_.isNull() || component_.isNull() || componentInstanceId_.isEmpty())
        {
            clearComponentInstance();

            return;
        }

        instanceIdLabel_->setText(componentInstanceId_);
        instanceNameEdit_->setText(componentInstance_->getInstanceName());

        rebuildParameterTable();
    }

    void SchematicComponentInstanceEditor::rebuildParameterTable()
    {
        if (parameterTable_ == nullptr)
        {
            return;
        }

        updatingParameterTable_ = true;

        {
            QSignalBlocker blocker(parameterTable_);

            parameterTable_->clearContents();
            parameterTable_->setRowCount(0);

            if (component_.isNull())
            {
                parameterNamesByValueId_.clear();

                updatingParameterTable_ = false;

                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>> parameters = component_->getParameters();

            if (parameters.isNull())
            {
                parameterNamesByValueId_.clear();

                updatingParameterTable_ = false;

                return;
            }

            rebuildParameterNameMap();

            int userParameterCount = 0;

            for (const QSharedPointer<AL_IPXACTModels::Parameter>& parameter : *parameters)
            {
                if (parameter.isNull())
                {
                    continue;
                }

                const QString resolve = parameter->getValueResolve().trimmed();

                if (resolve.compare(QStringLiteral("user"), Qt::CaseInsensitive) != 0)
                {
                    continue;
                }

                ++userParameterCount;

                const QString parameterId = parameter->getValueId().trimmed();
                const QString parameterName = displayParameterName(parameter);
                const QString parameterValue = valueForParameter(parameter);
                const QString parameterType = parameter->getType().trimmed();

                const int row = parameterTable_->rowCount();

                parameterTable_->insertRow(row);

                auto* parameterItem = new QTableWidgetItem(parameterName);
                parameterItem->setFlags(parameterItem->flags() & ~Qt::ItemIsEditable);
                parameterItem->setData(Qt::UserRole, parameterId);

                parameterTable_->setItem(row, 0, parameterItem);

                auto* valueItem = new QTableWidgetItem(parameterValue);
                valueItem->setData(Qt::UserRole, parameterId);

                parameterTable_->setItem(row, 1, valueItem);

                auto* typeItem = new QTableWidgetItem(parameterType);
                typeItem->setFlags(typeItem->flags() & ~Qt::ItemIsEditable);
                typeItem->setData(Qt::UserRole, parameterId);

                parameterTable_->setItem(row, 2, typeItem);
            }
        }

        updatingParameterTable_ = false;

        parameterTable_->resizeRowsToContents();
    }

    void SchematicComponentInstanceEditor::rebuildParameterNameMap()
    {
        parameterNamesByValueId_.clear();
        parameterValueIdsByName_.clear();

        if (component_.isNull())
        {
            return;
        }

        const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>> parameters = component_->getParameters();

        if (parameters.isNull())
        {
            return;
        }
        for (const QSharedPointer<AL_IPXACTModels::Parameter>& parameter : *parameters)
        {
            if (parameter.isNull())
            {
                continue;
            }

            const QString parameterId = parameter->getValueId().trimmed();
            const QString parameterName = displayParameterName(parameter).trimmed();

            if (parameterId.isEmpty() || parameterName.isEmpty())
            {
                continue;
            }

            parameterNamesByValueId_.insert(parameterId, parameterName);

            if (parameterValueIdsByName_.contains(parameterName))
            {
                const QString existingId = parameterValueIdsByName_.value(parameterName);

                if (existingId.compare(parameterId, Qt::CaseInsensitive) != 0)
                {
                    //qWarning()
                    //    << "[SCHEMATIC_INSTANCE_EDITOR]"
                    //    << "duplicateParameterName"
                    //    << "name="
                    //    << parameterName
                    //    << "existingId="
                    //    << existingId
                    //    << "newId="
                    //    << parameterId;

                    emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_SideToolTab, ELogType::Warning, QStringLiteral("Instance already has same name as Parameter (%1) with ID (%2).").arg(parameterName).arg(existingId));

                    parameterValueIdsByName_.remove(parameterName);

                    continue;
                }
            }

            parameterValueIdsByName_.insert(parameterName, parameterId);
        }
    }

    QString SchematicComponentInstanceEditor::valueForParameter(const QSharedPointer<AL_IPXACTModels::Parameter>& parameter) const
    {
        if (parameter.isNull())
        {
            return QString();
        }

        const QString parameterId = parameter->getValueId().trimmed();

        QString rawValue;

        if (parameterId.isEmpty())
        {
            rawValue = parameter->getValue();
        }
        else
        {
            const QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef = componentInstance_->getComponentRef();

            if (!componentRef.isNull())
            {
                const QString instanceValue = componentRef->getSingleConfigurableElementValue(parameterId);

                if (!instanceValue.isNull() && !instanceValue.isEmpty())
                {
                    rawValue = instanceValue;
                }
            }

            if (rawValue.isEmpty())
            {
                rawValue = parameter->getValue();
            }
        }

        return displayParameterValue(rawValue);
    }

    QString SchematicComponentInstanceEditor::displayParameterName(const QSharedPointer<AL_IPXACTModels::Parameter>& parameter) const
    {
        if (parameter.isNull())
        {
            return QString();
        }

        const QString displayName = parameter->displayName().trimmed();

        if (!displayName.isEmpty())
        {
            return displayName;
        }

        const QString name = parameter->name().trimmed();

        if (!name.isEmpty())
        {
            return name;
        }

        const QString parameterId = parameter->getValueId().trimmed();

        if (!parameterId.isEmpty())
        {
            return parameterId;
        }

        return tr("(unnamed)");
    }

    QString SchematicComponentInstanceEditor::displayParameterValue(const QString& value) const
    {
        if (value.isEmpty() || parameterNamesByValueId_.isEmpty())
        {
            return value;
        }

        QString result = value;

        QStringList parameterIds = parameterNamesByValueId_.keys();

        std::sort(parameterIds.begin(), parameterIds.end(), [](const QString& left, const QString& right)
            {
                return left.size() > right.size();
            });

        QStringList escapedIds;

        for (const QString& parameterId : parameterIds)
        {
            if (!parameterId.isEmpty())
            {
                escapedIds.append(QRegularExpression::escape(parameterId));
            }
        }

        if (escapedIds.isEmpty())
        {
            return result;
        }

        const QString pattern = QStringLiteral("(?<![A-Za-z0-9_])(?:%1)(?![A-Za-z0-9_])").arg(escapedIds.join(QStringLiteral("|")));

        const QRegularExpression expression(pattern);

        if (!expression.isValid())
        {
            //qWarning()
            //    << "[SCHEMATIC_INSTANCE_EDITOR]"
            //    << "parameterValueDisplayExpressionInvalid"
            //    << "pattern="
            //    << pattern;

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_SideToolTab, ELogType::Warning, QStringLiteral("Parameter value has invalid display expression. Pattern : %1").arg(pattern));

            return value;
        }

        QRegularExpressionMatchIterator iterator = expression.globalMatch(value);

        struct Replacement
        {
            int start;
            int length;
            QString replacement;
        };

        QList<Replacement> replacements;

        while (iterator.hasNext())
        {
            const QRegularExpressionMatch match = iterator.next();

            const QString parameterId = match.captured(0);

            const auto found = parameterNamesByValueId_.constFind(parameterId);

            if (found == parameterNamesByValueId_.constEnd())
            {
                continue;
            }

            const QString parameterName = found.value();

            if (parameterName.isEmpty() || parameterName == parameterId)
            {
                continue;
            }

            Replacement replacement;
            replacement.start = match.capturedStart(0);
            replacement.length = match.capturedLength(0);
            replacement.replacement = parameterName;
            
            replacements.append(replacement);
        }

        for (auto iterator = replacements.crbegin(); iterator != replacements.crend(); ++iterator)
        {
            result.replace(iterator->start, iterator->length, iterator->replacement);
        }

        return result;
    }

    QString SchematicComponentInstanceEditor::modelParameterValue(const QString& displayValue) const
    {
        if (displayValue.isEmpty() || parameterValueIdsByName_.isEmpty())
        {
            return displayValue;
        }

        QString result = displayValue;

        QStringList parameterNames = parameterValueIdsByName_.keys();

        std::sort(
            parameterNames.begin(),
            parameterNames.end(),
            [](const QString& left, const QString& right)
            {
                return left.size() > right.size();
            });

        QStringList escapedNames;

        for (const QString& parameterName : parameterNames)
        {
            if (!parameterName.isEmpty())
            {
                escapedNames.append(QRegularExpression::escape(parameterName));
            }
        }

        if (escapedNames.isEmpty())
        {
            return result;
        }

        const QString pattern = QStringLiteral("(?<![A-Za-z0-9_])(?:%1)(?![A-Za-z0-9_])").arg(escapedNames.join(QStringLiteral("|")));

        const QRegularExpression expression(pattern);

        if (!expression.isValid())
        {
            //qWarning()
            //    << "[SCHEMATIC_INSTANCE_EDITOR]"
            //    << "parameterModelExpressionInvalid"
            //    << "pattern="
            //    << pattern;

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_SideToolTab, ELogType::Warning, QStringLiteral("Parameter model has invalid expression. Pattern : %1").arg(pattern));

            return displayValue;
        }

        QRegularExpressionMatchIterator iterator = expression.globalMatch(displayValue);

        struct Replacement
        {
            int start;
            int length;
            QString replacement;
        };

        QList<Replacement> replacements;

        while (iterator.hasNext())
        {
            const QRegularExpressionMatch match = iterator.next();

            const QString parameterName = match.captured(0);

            const auto found = parameterValueIdsByName_.constFind(parameterName);

            if (found == parameterValueIdsByName_.constEnd())
            {
                continue;
            }

            const QString parameterId = found.value();

            if (parameterId.isEmpty() || parameterId == parameterName)
            {
                continue;
            }

            Replacement replacement;
            replacement.start = match.capturedStart(0);
            replacement.length = match.capturedLength(0);
            replacement.replacement = parameterId;
            
            replacements.append(replacement);
        }

        for (auto iterator = replacements.crbegin(); iterator != replacements.crend(); ++iterator)
        {
            result.replace(iterator->start, iterator->length, iterator->replacement);
        }

        return result;
    }

    QString SchematicComponentInstanceEditor::parameterIdForRow(int row) const
    {
        if (parameterTable_ == nullptr || row < 0 || row >= parameterTable_->rowCount())
        {
            return QString();
        }

        QTableWidgetItem* item = parameterTable_->item(row, 1);

        if (item == nullptr)
        {
            return QString();
        }

        return item->data(Qt::UserRole).toString().trimmed();
    }

    bool SchematicComponentInstanceEditor::setParameterValue(const QString& parameterId, const QString& value)
    {
        if (componentInstance_.isNull())
        {
            return false;
        }

        const QString normalizedId = parameterId.trimmed();

        if (normalizedId.isEmpty())
        {
            return false;
        }

        const QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef = componentInstance_->getComponentRef();

        if (componentRef.isNull())
        {
            return false;
        }

        const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue>>> oldValues = componentRef->getConfigurableElementValues();

        if (oldValues.isNull())
        {
            return false;
        }

        auto newValues = QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue>>> (new QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue>>());

        bool found = false;

        for (const QSharedPointer<AL_IPXACTModels::ConfigurableElementValue>& oldValue : *oldValues)
        {
            if (oldValue.isNull())
            {
                continue;
            }

            const QString oldReferenceId = oldValue->getReferenceId();

            if (oldReferenceId.compare(normalizedId, Qt::CaseInsensitive) == 0)
            {
                newValues->append(QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> (new AL_IPXACTModels::ConfigurableElementValue(value, oldReferenceId)));

                found = true;
            }
            else
            {
                newValues->append(oldValue);
            }
        }

        if (!found)
        {
            newValues->append(QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> (new AL_IPXACTModels::ConfigurableElementValue(value, normalizedId)));
        }

        componentRef->setConfigurableElementValues(newValues);

        emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_SideToolTab, ELogType::Info, QStringLiteral("Parameter (%1) is set as (%2) on Instance (%1).").arg(normalizedId).arg(value).arg(componentInstanceId_));

        return true;
    }

    void SchematicComponentInstanceEditor::onParameterItemChanged(QTableWidgetItem* item)
    {
        if (updatingParameterTable_)
        {
            return;
        }

        if (item == nullptr)
        {
            return;
        }

        if (item->column() != 1)
        {
            return;
        }

        const int row = item->row();

        const QString parameterId = parameterIdForRow(row);

        if (parameterId.isEmpty())
        {
            return;
        }

        const QString displayValue = item->text();

        const QString modelValue = modelParameterValue(displayValue);

        const bool changed = setParameterValue(parameterId, modelValue);

        if (!changed)
        {
            updatingParameterTable_ = true;

            QSignalBlocker blocker(parameterTable_);

            QSharedPointer<AL_IPXACTModels::Parameter> parameter;

            if (!component_.isNull())
            {
                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>> parameters = component_->getParameters();

                if (!parameters.isNull())
                {
                    for (const QSharedPointer<AL_IPXACTModels::Parameter>& candidate : *parameters)
                    {
                        if (candidate.isNull())
                        {
                            continue;
                        }

                        if (candidate->getValueId().trimmed().compare(parameterId, Qt::CaseInsensitive) == 0)
                        {
                            parameter = candidate;

                            break;
                        }
                    }
                }
            }

            if (!parameter.isNull())
            {
                item->setText(valueForParameter(parameter));
            }

            updatingParameterTable_ = false;

            return;
        }

        markParameterRowModified(row, true);

        emit componentInstanceParameterChanged(componentInstanceId_, parameterId, modelValue);
    }

    void SchematicComponentInstanceEditor::markParameterRowModified(int row, bool modified)
    {
        if (parameterTable_ == nullptr || row < 0 || row >= parameterTable_->rowCount())
        {
            return;
        }

        QTableWidgetItem* nameItem = parameterTable_->item(row, 0);

        if (nameItem == nullptr)
        {
            return;
        }

        if (modified)
        {
            nameItem->setToolTip(tr("Modified"));

            QFont font = nameItem->font();

            font.setBold(true);

            nameItem->setFont(font);
        }
    }

    QString SchematicComponentInstanceEditor::componentInstanceId() const
    {
        return componentInstanceId_;
    }

    void SchematicComponentInstanceEditor::onCloseClicked()
    {
        emit closeRequested();
    }
}
