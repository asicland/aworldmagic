//-----------------------------------------------------------------------------
// File: ConfigurableElementsModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 12.08.2011
//
// Description:
// Model class to manage the configurable element values being edited.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsColumns.h>
#include "ConfigurableElementsModel.h"

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::ConfigurableElementsModel()
    //-----------------------------------------------------------------------------
    ConfigurableElementsModel::ConfigurableElementsModel(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> configurableElementExpressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> defaultValueFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> configurableElementExpressionParser,
        QSharedPointer<AL_KactusAPI::ExpressionParser> defaultValueParser, QObject *parent):
    QAbstractItemModel(parent),
    ParameterizableTable(parameterFinder),
    configurableElements_(),
    choices_(),
    configurableElementExpressionFormatter_(configurableElementExpressionFormatter),
    defaultValueFormatter_(defaultValueFormatter),
    defaultValueParser_(defaultValueParser),
    validator_(0),
    itemConfigurableElementValues_(0)
    {
        setExpressionParser(configurableElementExpressionParser);

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > noChoices(new QList<QSharedPointer<AL_IPXACTModels::Choice> >());
        validator_ = QSharedPointer<AL_KactusAPI::Validator::ParameterValidator>(
            new AL_KactusAPI::Validator::ParameterValidator(configurableElementExpressionParser, noChoices));
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::setParameters()
    //-----------------------------------------------------------------------------
    void ConfigurableElementsModel::setParameters(QString const& containingItemName,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > choices,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > storedConfigurableElements)
    {
        containingItemName_ = containingItemName;
        choices_ = choices;
        itemConfigurableElementValues_ = storedConfigurableElements;

        beginResetModel();

        configurableElements_.clear();

        if (parameters)
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> parameterPointer : *parameters)
            {
                QString configuratedValue = parameterPointer->getValue();
                QString evaluatedDefaultValue = evaluateValue(ConfigurableElementsColumns::DEFAULT_VALUE,
                    parameterPointer->getChoiceRef(), parameterPointer->getValue());

                QSharedPointer<EditorConfigurableElement> newElement(new EditorConfigurableElement(
                    parameterPointer, evaluatedDefaultValue, configuratedValue));
                configurableElements_.append(newElement);
            }
        }
    
        validator_->componentChange(choices);

        restoreStoredConfigurableElements();

        endResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::clear()
    //-----------------------------------------------------------------------------
    void ConfigurableElementsModel::clear() 
    {
	    beginResetModel();
        configurableElements_.clear();
	    endResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::rowCount()
    //-----------------------------------------------------------------------------
    int ConfigurableElementsModel::rowCount(QModelIndex const& parent) const 
    {
        if (!parent.isValid())
        {
            return configurableElements_.size();
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::columnCount()
    //-----------------------------------------------------------------------------
    int ConfigurableElementsModel::columnCount(QModelIndex const& /*parent*/) const 
    {
        return ConfigurableElementsColumns::COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::data()
    // Changed: 23.10.2026 — Color the read-only Value cell and the editable f(x) cell
    // from the same validity check.
    //-----------------------------------------------------------------------------
    QVariant ConfigurableElementsModel::data(QModelIndex const& index, int role) const 
    {
        if (role == getItemConfigurableElementValuesRole)
        {
            return QVariant::fromValue(getItemConfigurableElementValues());
        }
        else if (role == getConfigurableElementsFromTableRole)
        {
            return QVariant::fromValue(getConfigurableElements());
        }
        else if (!isIndexValid(index))
        {
            return QVariant();
        }

        QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

        if (role == Qt::ForegroundRole)
        {
            if (element->getEvaluatedDefaultValue().isEmpty())
            {
                return KactusColors::ERROR;
            }
            // Changed: 23.10.2026 — Value stays read-only but still turns red when the expression is invalid.
            // f(x) uses the same color on rows the user can edit.
            else if ((index.column() == ConfigurableElementsColumns::VALUE ||
                index.column() == ConfigurableElementsColumns::EXPRESSION) && isParameterEditable(index))
            {
                return blackForValidOrRedForInvalidIndex(index);
            }
            else
            {
                return KactusColors::DISABLED_TEXT;
            }
        }
	    else if (role == Qt::DisplayRole) 
        {
            return valueForIndex(index);
	    }
        else if (role == Qt::EditRole)
        {
            return expressionOrValueForIndex(index);
        }
        else if (role == Qt::ToolTipRole)
        {
            return tooltipForIndex(index);
        }
        else if (role == Qt::FontRole)
        {
            return italicForEvaluatedValue(index);
        }
        else if (role == Qt::DecorationRole)
        {
            if (index.parent().isValid() && index.column() == ConfigurableElementsColumns::NAME &&
                !element->getReferencedParameter()->getChoiceRef().isEmpty())
            {
                return QIcon(":/resources/Res/paginator.png");
            }
        }
        else if (role == deletableElementCheckRole)
        {
            return isElementDeletable(index);
        }
        else if (role == parameterIDRole)
        {
            return parameterIDForIndex(index);
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::headerData()
    // Changed: 23.10.2026 — Value is the evaluated result. The next column is f(x).
    //-----------------------------------------------------------------------------
    QVariant ConfigurableElementsModel::headerData(int section, Qt::Orientation orientation, int role) const 
    {
	    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) 
        {
            if (section == ConfigurableElementsColumns::NAME)
            {
                return tr("Name");
            }
            else if (section == ConfigurableElementsColumns::VALUE)
            {
                // Changed: 23.10.2026 — Drop the f(x) suffix. The expression has its own column.
                return tr("Value");
            }
            else if (section == ConfigurableElementsColumns::EXPRESSION)
            {
                // Changed: 23.10.2026 — getExpressionSymbol() starts with ", " for titles that
                // already name the column. This header is only the symbol.
                QString expressionHeader = getExpressionSymbol();
                const QString commaPrefix = QStringLiteral(", ");
                if (expressionHeader.startsWith(commaPrefix))
                {
                    expressionHeader.remove(0, commaPrefix.size());
                }
                return expressionHeader;
            }
            else if (section == ConfigurableElementsColumns::DEFAULT_VALUE)
            {
                return tr("Default value");
            }
            else if (section == ConfigurableElementsColumns::CHOICE)
            {
                return tr("Choice");
            }
            else if (section == ConfigurableElementsColumns::ARRAY_LEFT)
            {
                return tr("Array left");
            }
            else if (section == ConfigurableElementsColumns::ARRAY_RIGHT)
            {
                return tr("Array right");
            }
            else if (section == ConfigurableElementsColumns::TYPE)
            {
                return tr("Type");
            }
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::setData()
    // Changed: 23.10.2026 — The f(x) column writes the configurable element value and
    // refreshes the evaluated Value cell in the same row.
    //-----------------------------------------------------------------------------
    bool ConfigurableElementsModel::setData(QModelIndex const& index, QVariant const& value, int role) 
    {
        if (!isIndexValid(index))
        {
            return false;
        }
    
        // Changed: 23.10.2026 — Edit the expression. An empty commit restores the parameter default.
        if (role == Qt::EditRole && index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
            QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

            // Return default value or set new value.
            if (!value.isValid() || value.toString().isEmpty() ||
                value.toString() == element->getReferencedParameter()->getValue())
            {
                element->setConfiguratedValue(element->getReferencedParameter()->getValue());
            }
            else
            {
                element->setConfiguratedValue(value.toString());
            }

            // Changed: 23.10.2026 — VALUE and EXPRESSION are adjacent, so one range repaints both.
            QModelIndex valueIndex = index.sibling(index.row(), ConfigurableElementsColumns::VALUE);
            QModelIndex expressionIndex = index.sibling(index.row(), ConfigurableElementsColumns::EXPRESSION);
            emit dataChanged(valueIndex, expressionIndex);
            emit contentChanged();
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::flags()
    // Changed: 23.10.2026 — Only the f(x) column is editable. Value shows the result.
    //-----------------------------------------------------------------------------
    Qt::ItemFlags ConfigurableElementsModel::flags(QModelIndex const& index) const 
    {
	    if (!index.isValid())
        {
		    return Qt::NoItemFlags;
        }

        if (!isParameterEditable(index))
        {
            return Qt::ItemIsSelectable | Qt::ItemIsEnabled;
        }

        // Changed: 23.10.2026 — User input is the expression, not the evaluated number.
        if (index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
    	    return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable;
        }
        else
        {
            return Qt::ItemIsSelectable | Qt::ItemIsEnabled;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::isParameterEditable()
    //-----------------------------------------------------------------------------
    bool ConfigurableElementsModel::isParameterEditable(QModelIndex const& index) const
    {
        if (isIndexValid(index))
        {
            QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

            return (!element->getReferencedParameter()->getValueResolve().isEmpty() &&
                element->getReferencedParameter()->getValueResolve().compare(QStringLiteral("immediate")) != 0);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::isValidExpressionColumn()
    //-----------------------------------------------------------------------------
    bool ConfigurableElementsModel::isValidExpressionColumn(QModelIndex const& index) const
    {
        return index.column() == ConfigurableElementsColumns::VALUE ||
            index.column() == ConfigurableElementsColumns::DEFAULT_VALUE;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::valueForIndex()
    // Changed: 23.10.2026 — f(x) displays the expression with parameter ids replaced by names.
    //-----------------------------------------------------------------------------
    QVariant ConfigurableElementsModel::valueForIndex(QModelIndex const& index) const
    {
        if (!isIndexValid(index))
        {
            return false;
        }

        QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

        if (index.column() == ConfigurableElementsColumns::NAME)
        {
            return element->getReferencedParameter()->name();
        }
        else if (index.column() == ConfigurableElementsColumns::VALUE)
        {
            return evaluateValue(index.column(), element->getReferencedParameter()->getChoiceRef(),
                element->getConfiguratedValue());
        }
        else if (index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
            // Changed: 23.10.2026 — Show parameter names. EditRole still returns the stored id.
            return configurableElementExpressionFormatter_->formatReferringExpression(
                element->getConfiguratedValue());
        }
        else if (index.column() == ConfigurableElementsColumns::DEFAULT_VALUE)
        {
            return element->getEvaluatedDefaultValue();
        }
        else if (index.column() == ConfigurableElementsColumns::CHOICE)
        {
            return element->getReferencedParameter()->getChoiceRef();
        }
        else if (index.column() == ConfigurableElementsColumns::ARRAY_LEFT)
        {
            return element->getReferencedParameter()->getArrayLeft();
        }
        else if (index.column() == ConfigurableElementsColumns::ARRAY_RIGHT)
        {
            return element->getReferencedParameter()->getArrayRight();
        }
        else if (index.column() == ConfigurableElementsColumns::TYPE)
        {
            return element->getType();
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::evaluateValueForIndex()
    //-----------------------------------------------------------------------------
    QString ConfigurableElementsModel::evaluateValue(int column, QString const& choiceName,
        QString const& value) const
    {
        if (!choiceName.isEmpty())
        {
            QSharedPointer<AL_IPXACTModels::Choice> choice = findChoice(choiceName);

            if (value.contains(QLatin1Char('{')) && value.contains(QLatin1Char('}')))
            {
                return matchArrayValuesToSelectedChoice(choice, value);
            }
            else
            {
                return findDisplayValueForEnumeration(choice, value);
            }
        }
        else if (column == ConfigurableElementsColumns::VALUE)
        {
            return ParameterizableTable::formattedValueFor(value);
        }
        else
        {
            return formattedValueFor(value);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::formattedValueFor()
    //-----------------------------------------------------------------------------
    QString ConfigurableElementsModel::formattedValueFor(QString const& expression) const
    {
        bool isValidExpression = false;
        QString value = defaultValueParser_->parseExpression(expression, &isValidExpression);
        if (isValidExpression)
        {
            AL_KactusAPI::Validator::ValueFormatter formatter;
            return formatter.format(value,
                defaultValueParser_->baseForExpression(expression));
        }
        else
        {
            return QStringLiteral("n/a");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::findChoice()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Choice> ConfigurableElementsModel::findChoice(QString const& choiceName) const
    {
        for (auto const& choice : *choices_)
        {
            if (choice->name().compare(choiceName) == 0)
            {
                return choice;
            }
        }

        return QSharedPointer<AL_IPXACTModels::Choice>(new AL_IPXACTModels::Choice());
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::matchArrayValuesToSelectedChoice()
    //-----------------------------------------------------------------------------
    QString ConfigurableElementsModel::matchArrayValuesToSelectedChoice(QSharedPointer<AL_IPXACTModels::Choice> choice,
        QString const& arrayValue) const
    {
        QStringList parameterArray = arrayValue.split(',');
        parameterArray.first().remove('{');
        parameterArray.last().remove('}');

        QStringList resultingArray;

        for (QString const& value : parameterArray)
        {
            resultingArray.append(findDisplayValueForEnumeration(choice, value));
        }

        QString choiceValue = resultingArray.join(',');
        choiceValue.prepend('{');
        choiceValue.append('}');

        return choiceValue;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::findDisplayValueForEnumeration()
    //-----------------------------------------------------------------------------
    QString ConfigurableElementsModel::findDisplayValueForEnumeration(QSharedPointer<AL_IPXACTModels::Choice> choice,
        QString const& enumerationValue) const
    {
        QString value = parseExpressionToDecimal(enumerationValue);
        for (auto const& enumeration : *choice->enumerations())
        {
            if (enumeration->getValue().compare(value) == 0 && !enumeration->getText().isEmpty())
            {
                return enumeration->getText();
            }
        }

        return value;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::expressionOrValueForIndex()
    // Changed: 23.10.2026 — Value and f(x) both expose the stored expression. Value
    // stays an expression column so an unevaluated reference is drawn in italic.
    //-----------------------------------------------------------------------------
    QVariant ConfigurableElementsModel::expressionOrValueForIndex(QModelIndex const& index) const
    {
        if (!isIndexValid(index))
        {
            return false;
        }

        QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

        if (index.column() == ConfigurableElementsColumns::NAME)
        {
            return element->getReferencedParameter()->name();
        }
        else if (index.column() == ConfigurableElementsColumns::VALUE ||
            index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
            // Changed: 23.10.2026 — EditRole of f(x) is the stored id, not the display name.
            return element->getConfiguratedValue();
        }
        else if (index.column() == ConfigurableElementsColumns::DEFAULT_VALUE)
        {
            return element->getReferencedParameter()->getValue();
        }
        else if (index.column() == ConfigurableElementsColumns::TYPE)
        {
            return element->getType();
        }

        return data(index, Qt::DisplayRole);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::tooltipForIndex()
    // Changed: 23.10.2026 — Validation errors stay on Value. The expression text is on f(x).
    //-----------------------------------------------------------------------------
    QString ConfigurableElementsModel::tooltipForIndex(QModelIndex const& index) const
    {
        if (!isIndexValid(index))
        {
            return QString();
        }

        QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

        if (element->getEvaluatedDefaultValue().isEmpty())
        {
            return QString("This parameter was not found in " + containingItemName_ + ".");
        }
        else if (index.column() == ConfigurableElementsColumns::NAME)
        {
            QString tooltip(element->getReferencedParameter()->name());
            if (!element->getReferencedParameter()->getChoiceRef().isEmpty())
            {
                QSharedPointer<AL_IPXACTModels::Choice> choice = findChoice(element->getReferencedParameter()->getChoiceRef());
                tooltip.append("<br>Possible values are:");

                for (auto const& enumeration : *choice->enumerations())
                {
                    tooltip.append("<br>" % enumeration->getValue());
                    if (!enumeration->getText().isEmpty())
                    {
                        tooltip.append(" (" % enumeration->getText() % ")");
                    }
                }
            }

            return tooltip;
        }

        else if (index.column() == ConfigurableElementsColumns::VALUE)
        {
            QString context = containingItemName_;
            QString defaultValue = element->getReferencedParameter()->getValue();

            QVector<QString> errorList;

            // Swap the parameter value and validate as if the value was the configurable value.
            element->getReferencedParameter()->setValue(element->getConfiguratedValue());
            validator_->findErrorsIn(errorList, element->getReferencedParameter(), context);
            element->getReferencedParameter()->setValue(defaultValue);

            if (!errorList.isEmpty())
            {
                return QStringList(errorList.toList()).join("\n");
            }

            // Changed: 23.10.2026 — The expression is visible in the f(x) column and its tooltip.
            return QString();
        }
        else if (index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
            return configurableElementExpressionFormatter_->formatReferringExpression(
                element->getConfiguratedValue());
        }
        else if (index.column() == ConfigurableElementsColumns::DEFAULT_VALUE)
        {
            return defaultValueFormatter_->formatReferringExpression(expressionOrValueForIndex(index).toString());
        }

        return QString();    
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::validateIndex()
    // Changed: 23.10.2026 — f(x) uses the same configurable-value check as Value.
    //-----------------------------------------------------------------------------
    bool ConfigurableElementsModel::validateIndex(QModelIndex const& index) const
    {
        if (!isIndexValid(index))
        {
            return false;
        }

        QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());

        if (index.column() == ConfigurableElementsColumns::NAME)
        {
            return validator_->hasValidName(element->getReferencedParameter());
        }
        // Changed: 23.10.2026 — Both cells turn red when the stored expression is invalid.
        else if (index.column() == ConfigurableElementsColumns::VALUE ||
            index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
            QString defaultValue = element->getReferencedParameter()->getValue();

            element->getReferencedParameter()->setValue(element->getConfiguratedValue());
            bool valid = validator_->hasValidValue(element->getReferencedParameter());
            element->getReferencedParameter()->setValue(defaultValue);
        
            return valid;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::onRemoveItem()
    //-----------------------------------------------------------------------------
    void ConfigurableElementsModel::onRemoveItem(QString const& elementID, int elementRow)
    {
        foreach (QSharedPointer<EditorConfigurableElement> element, configurableElements_)
        {
            if (element->getReferencedParameter() && element->getReferencedParameter()->getValueId() == elementID)
            {
                beginRemoveRows(QModelIndex(), elementRow, elementRow);

                configurableElements_.removeOne(element);

                endRemoveRows();

                emit contentChanged();
                return;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::onAddItem()
    //-----------------------------------------------------------------------------
    void ConfigurableElementsModel::onAddItem(QString const& elementID, QString const& elementValue, int elementRow)
    {
        QSharedPointer<AL_IPXACTModels::Parameter> unknownParameter = createUnknownParameter(elementID);

        QSharedPointer<EditorConfigurableElement> unknownElement(new EditorConfigurableElement(
            unknownParameter, QString(), elementValue));

        beginInsertRows(QModelIndex(), elementRow, elementRow);

        configurableElements_.insert(elementRow, unknownElement);

        endInsertRows();

        QModelIndex firstItemIndex = index(0, ConfigurableElementsColumns::NAME);
        QModelIndex lastItemIndex = index(configurableElements_.size() - 1, ConfigurableElementsColumns::NAME);

        emit dataChanged(firstItemIndex, lastItemIndex);
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::readStoredConfigurableElements()
    //-----------------------------------------------------------------------------
    void ConfigurableElementsModel::restoreStoredConfigurableElements()
    {
        if (itemConfigurableElementValues_)
        {
            for (QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element : *itemConfigurableElementValues_)
            {
                QSharedPointer<EditorConfigurableElement> storedElement = getStoredConfigurableElement(
                    element->getReferenceId());
                if (storedElement)
                {
                    storedElement->setConfiguratedValue(element->getConfigurableValue());
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::getStoredConfigurableElement()
    //-----------------------------------------------------------------------------
    QSharedPointer<EditorConfigurableElement> ConfigurableElementsModel::getStoredConfigurableElement(
        QString const& elementID)
    {
        for (auto const& element : configurableElements_)
        {
            if (element->getReferencedParameter() && element->getReferencedParameter()->getValueId() == elementID)
            {
                return element;
            }
        }

        QSharedPointer<AL_IPXACTModels::Parameter> newReferencedParameter = createUnknownParameter(elementID);
        QSharedPointer<EditorConfigurableElement> newConfigurableElement(new EditorConfigurableElement(
            newReferencedParameter, QString(), QString()));
        configurableElements_.append(newConfigurableElement);

        return newConfigurableElement;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::createUnknownParameter()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Parameter> ConfigurableElementsModel::createUnknownParameter(QString const& parameterID)
    {
        QSharedPointer<AL_IPXACTModels::Parameter> newReferencedParameter(new AL_IPXACTModels::Parameter());
        newReferencedParameter->setName(QStringLiteral("Unknown referenced ID"));
        newReferencedParameter->setValueId(parameterID);
        newReferencedParameter->setValueResolve(QStringLiteral("user"));

        return newReferencedParameter;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex ConfigurableElementsModel::index(int row, int column, const QModelIndex& ) const
    {
        QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(row);
        return createIndex(row, column, element.data());
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::parent()
    //-----------------------------------------------------------------------------
    QModelIndex ConfigurableElementsModel::parent(const QModelIndex &) const
    {
        return QModelIndex();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::isIndexValid()
    //-----------------------------------------------------------------------------
    bool ConfigurableElementsModel::isIndexValid(QModelIndex const& index) const
    {
        if (index.isValid() && index.row() >= 0 && index.row() < configurableElements_.size())
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::isElementDeletable()
    //-----------------------------------------------------------------------------
    bool ConfigurableElementsModel::isElementDeletable(QModelIndex const& index) const
    {
        QSharedPointer<EditorConfigurableElement> elemenet = configurableElements_.at(index.row());
        return elemenet->getEvaluatedDefaultValue().isEmpty();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::getConfigurableElements()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<EditorConfigurableElement> > ConfigurableElementsModel::getConfigurableElements() const
    {
        return configurableElements_;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::parameterIDForIndex()
    //-----------------------------------------------------------------------------
    QString ConfigurableElementsModel::parameterIDForIndex(QModelIndex const& index) const
    {
        QSharedPointer<AL_IPXACTModels::Parameter> referencedParamter = configurableElements_.at(index.row())->getReferencedParameter();
        if (referencedParamter)
        {
            return referencedParamter->getValueId();
        }

        return QString();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::getConfigurableElementValues()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > ConfigurableElementsModel::
        getItemConfigurableElementValues() const
    {
        return itemConfigurableElementValues_;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementsModel::emitDataChangeForID()
    // Changed: 23.10.2026 — Refresh Value and f(x) together after the stored expression changes.
    //-----------------------------------------------------------------------------
    void ConfigurableElementsModel::emitDataChangeForID(QString const& parameterID, QString const& newValue)
    {
        for (int i = 0; i < configurableElements_.size(); ++i)
        {
            QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(i);
            if (element->getReferencedParameter() && element->getReferencedParameter()->getValueId() == parameterID)
            {
                element->setConfiguratedValue(newValue);

                // Changed: 23.10.2026 — VALUE and EXPRESSION are adjacent, so one range repaints both.
                QModelIndex valueIndex = index(i, ConfigurableElementsColumns::VALUE, QModelIndex());
                QModelIndex expressionIndex = index(i, ConfigurableElementsColumns::EXPRESSION, QModelIndex());
                emit(dataChanged(valueIndex, expressionIndex));
                return;
            }
        }
    }

}; // end of 'namespace AL_UI'