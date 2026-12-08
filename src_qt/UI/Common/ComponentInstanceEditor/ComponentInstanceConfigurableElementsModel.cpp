//-----------------------------------------------------------------------------
// File: ComponentInstanceConfigurableElementsModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 17.08.2017
//
// Description:
// Model class to manage the configurable element values of component instances.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>

#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsColumns.h>
#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsModel.h>
#include <UI/Common/ComponentInstanceEditor/ParameterConfigurableElementsFilter.h>
#include <UI/Common/ComponentInstanceEditor/MissingConfigurableElementsFilter.h>
#include <UI/Common/ComponentInstanceEditor/EditorConfigurableElement.h>

#include "ComponentInstanceConfigurableElementsModel.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsModel::ComponentInstanceConfigurableElementsModel()
    //-----------------------------------------------------------------------------
    ComponentInstanceConfigurableElementsModel::ComponentInstanceConfigurableElementsModel(
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<ConfigurableElementFinder> elementFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> elementExpressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> defaultValueFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> elementExpressionParser, QSharedPointer<AL_KactusAPI::ExpressionParser> defaultValueParser,
        QObject* parent):
        ConfigurableElementsModel(parameterFinder, elementExpressionFormatter, defaultValueFormatter, 
            elementExpressionParser, defaultValueParser, parent),
    elementFinder_(elementFinder)
    {

    }

    //-----
    // Function: ComponentInstanceConfigurableElementsModel::setParameters()
    // Changed: 06.11.2026 — Keep the instance and view-configuration lists. A copied
    // QList dropped a new f(x) override when the instance was selected again.
    //-----------------------------------------------------------------------------
    void ComponentInstanceConfigurableElementsModel::setParameters(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration)
    {
        // Changed: 06.11.2026 — Edit the lists the design and design configuration already own.
        if (instance)
        {
            _InstanceConfigurableElementValues = instance->getConfigurableElementValues();
        }
        else
        {
            _InstanceConfigurableElementValues.clear();
        }

        if (viewConfiguration)
        {
            _ViewConfigurableElementValues = viewConfiguration->getViewConfigurableElements();
        }
        else
        {
            _ViewConfigurableElementValues.clear();
        }

        containingItemName_ = instance->getInstanceName();
        choices_ = component->getChoices();

        beginResetModel();

        configurableElements_.clear();

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters = component->getParameters();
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

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > moduleParameters =
            getModuleParameters(component, viewConfiguration);
        if (moduleParameters)
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> moduleParameterPointer : *moduleParameters)
            {
                QString configuratedValue = moduleParameterPointer->getValue();
                QString evaluatedDefaultValue = evaluateValue(ConfigurableElementsColumns::DEFAULT_VALUE,
                    moduleParameterPointer->getChoiceRef(), moduleParameterPointer->getValue());

                QSharedPointer<EditorConfigurableElement> newElement(new EditorConfigurableElement(
                    moduleParameterPointer, evaluatedDefaultValue, configuratedValue));
                newElement->setType(QString("Module Parameter"));
                configurableElements_.append(newElement);
            }
        }

        validator_->componentChange(component->getChoices());

        // Changed: 06.11.2026 — Restore component-parameter overrides, then module-parameter overrides.
        itemConfigurableElementValues_ = _InstanceConfigurableElementValues;
        restoreStoredConfigurableElements();
        itemConfigurableElementValues_ = _ViewConfigurableElementValues;
        restoreStoredConfigurableElements();
        itemConfigurableElementValues_ = _InstanceConfigurableElementValues;

        elementFinder_->setConfigurableElementList(configurableElements_);

        endResetModel();
    }

    //-----
    // Function: ComponentInstanceConfigurableElementsModel::data()
    // Date: 06.11.2026
    // Returns the instance or view-configuration list so a new f(x) is stored on the design.
    //-----
    QVariant ComponentInstanceConfigurableElementsModel::data(const QModelIndex& index, int role) const
    {
        if (role == getItemConfigurableElementValuesRole)
        {
            return QVariant::fromValue(ConfigurableElementListForRow(index));
        }

        return ConfigurableElementsModel::data(index, role);
    }

    //-----
    // Function: ComponentInstanceConfigurableElementsModel::ConfigurableElementListForRow()
    // Date: 06.11.2026
    // Module Parameter rows are stored on the view configuration. Other rows use the instance.
    //-----
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > >
        ComponentInstanceConfigurableElementsModel::ConfigurableElementListForRow(QModelIndex const& index) const
    {
        if (isIndexValid(index))
        {
            QSharedPointer<EditorConfigurableElement> element = configurableElements_.at(index.row());
            if (element && element->getType() == QStringLiteral("Module Parameter"))
            {
                return _ViewConfigurableElementValues;
            }
        }

        return _InstanceConfigurableElementValues;
    }

    //-----
    // Function: ComponentInstanceConfigurableElementsModel::setData()
    // Date: 06.11.2026
    // Rewrites a unique parameter name in the f(x) expression to that parameter's id
    // before the base model stores it, so Value evaluates to the parameter value.
    //-----
    bool ComponentInstanceConfigurableElementsModel::setData(const QModelIndex& index, const QVariant& value, int role)
    {
        if (role == Qt::EditRole && index.column() == ConfigurableElementsColumns::EXPRESSION)
        {
            QString expression = value.toString();
            if (!expression.isEmpty())
            {
                QString resolvedExpression = ResolveUniqueParameterNames(expression);
                if (resolvedExpression != expression)
                {
                    return ConfigurableElementsModel::setData(index, resolvedExpression, role);
                }
            }
        }

        return ConfigurableElementsModel::setData(index, value, role);
    }

    //-----
    // Function: ComponentInstanceConfigurableElementsModel::ResolveUniqueParameterNames()
    // Date: 06.11.2026
    // Turns a uniquely named parameter token into its id. The same character class as
    // ExpressionFormatter keeps operators such as '+' outside the token.
    //-----
    QString ComponentInstanceConfigurableElementsModel::ResolveUniqueParameterNames(QString const& expression) const
    {
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder = getParameterFinder();
        if (!parameterFinder)
        {
            return expression;
        }

        // Same token characters ExpressionFormatter keeps when it splits an expression. Added: 06.11.2026
        static const QRegularExpression tokenExpression(QStringLiteral("[a-zA-Z0-9:_.]+"));
        QString resolvedExpression;
        qsizetype previousEnd = 0;

        QRegularExpressionMatchIterator tokenMatches = tokenExpression.globalMatch(expression);
        while (tokenMatches.hasNext())
        {
            QRegularExpressionMatch tokenMatch = tokenMatches.next();
            resolvedExpression.append(expression.mid(previousEnd, tokenMatch.capturedStart() - previousEnd));

            QString token = tokenMatch.captured();
            // Id written in place of a unique parameter name. Added: 06.11.2026
            QString parameterId = token;
            if (parameterFinder->hasId(token))
            {
                QSharedPointer<AL_IPXACTModels::Parameter> parameter = parameterFinder->getParameterWithID(token);
                if (parameter && !parameter->getValueId().isEmpty() && parameter->getValueId() != token)
                {
                    parameterId = parameter->getValueId();
                }
            }

            resolvedExpression.append(parameterId);
            previousEnd = tokenMatch.capturedEnd();
        }

        resolvedExpression.append(expression.mid(previousEnd));
        return resolvedExpression;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstanceConfigurableElementsModel::getModuleParameters()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > ComponentInstanceConfigurableElementsModel::
        getModuleParameters(QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration)
    {
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters (new QList<QSharedPointer<AL_IPXACTModels::Parameter> > ());

        if (viewConfiguration && !viewConfiguration->getViewReference().isEmpty())
        {
            QString referencedView = viewConfiguration->getViewReference();
            for (QSharedPointer<AL_IPXACTModels::View> view : *component->getViews())
            {
                if (view->name() == referencedView)
                {
                    QString referencedComponentInstantiation = view->getComponentInstantiationRef();
                    if (!referencedComponentInstantiation.isEmpty())
                    {
                        for (QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation : *component->getComponentInstantiations())
                        {
                            if (instantiation->name() == referencedComponentInstantiation)
                            {
                                for (QSharedPointer<AL_IPXACTModels::ModuleParameter> moduleParameter : *instantiation->getModuleParameters())
                                {
                                    parameters->append(moduleParameter);
                                }
                                break;
                            }
                        }
                    }

                    break;
                }
            }
        }

        return parameters;
    }

}; // end of 'namespace AL_UI'