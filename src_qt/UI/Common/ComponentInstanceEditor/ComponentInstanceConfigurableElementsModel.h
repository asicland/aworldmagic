//-----------------------------------------------------------------------------
// File: ComponentInstanceConfigurableElementsModel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 17.08.2017
//
// Description:
// Model class to manage the configurable element values of component instances.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsModel.h>
#include <UI/Editor/ComponentEditor/common/ConfigurableElementFinder.h>

namespace AL_UI
{


    //-----------------------------------------------------------------------------
    //! Model class to manage the configurable element values of component instances.
    //-----------------------------------------------------------------------------
    class ComponentInstanceConfigurableElementsModel : public ConfigurableElementsModel
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
	     *      @param [in] parameterFinder             The parameter finder.
	     *      @param [in] elementFinder               Configurable elements finder.
	     *      @param [in] elementExpressionFormatter  Expression formatter for configurable element values.
	     *      @param [in] defaultAL_KactusAPI::Validator::ValueFormatter       Expression formatter for default values.
	     *      @param [in] elementExpressionParser     Parser for configurable element values.
	     *      @param [in] defaultValueParser          Parser for default values.
	     *      @param [in] parent                      The parent object.
	     */
	    ComponentInstanceConfigurableElementsModel(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<ConfigurableElementFinder> elementFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> elementExpressionFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> defaultValueFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionParser> elementExpressionParser,
            QSharedPointer<AL_KactusAPI::ExpressionParser> defaultValueParser, QObject* parent);

	    /*!
	     *  The destructor.
	     */
        virtual ~ComponentInstanceConfigurableElementsModel() = default;

	    // Changed: 06.11.2026 — Edits the instance and view-configuration lists in place.
	    /*!
	     *  Set the parameters for configurable element values.
	     *
	     *      @param [in] component           Pointer to the component referenced by the component instance.
         *      @param [in] instance            Pointer to the component instance being edited.
         *      @param [in] viewConfiguration   Pointer to the active view of the instanced component.
	     */
        void setParameters(QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration);

        /*!
         *  Return the configurable-element list the edit command should change.
         *  Added: 06.11.2026
         *
         *  getItemConfigurableElementValuesRole returns the view-configuration list
         *  for a Module Parameter row and the component instance list for every
         *  other row. A new f(x) is appended to that list, so reopening the instance
         *  restores it. Other roles use the base model.
         *
         *      @param [in] index   Row being edited.
         *      @param [in] role    Requested data role.
         *
         *      @return The owning configurable-element list, or the base-model value.
         */
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

        /*!
         *  Store the f(x) expression, rewriting a unique parameter name to its id.
         *  Added: 06.11.2026
         *
         *  Design and top-component parameters are visible through the model finder. A token
         *  that names exactly one of them is stored as that parameter's id so Value evaluates
         *  to the parameter value. Duplicated names and unknown tokens stay as typed.
         *
         *      @param [in] index   Identifies the object which data is to be saved.
         *      @param [in] value   Contains the data to be saved.
         *      @param [in] role    Identifies the type of the data to be saved.
         *
         *      @return True if data was saved successfully.
         */
        bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;

    signals:

        /*!
         *  Signal for connecting the root item models to the flag for displaying immediate values.
         *
         *      @param [in] show    Flag for displaying the immediate values.
         */
        void showImmediateValuesInModels(bool show);

        /*!
         *  Emitted to invalidate the assigned filter.
         */
        void invalidateFilter();

    private:

        //! No copying. //! No assignment.
        ComponentInstanceConfigurableElementsModel(const ComponentInstanceConfigurableElementsModel& other);
        ComponentInstanceConfigurableElementsModel& operator=(const ComponentInstanceConfigurableElementsModel& other);

        /*!
         *  Get the list of contained module parameters.
         *
         *      @param [in] component           The component containing the module parameters.
         *      @param [in] viewConfiguration   View configuration assigned to the component instance.
         *
         *      @return Module parameters contained within the selected view configuration.
         */
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > getModuleParameters(
            QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration);

        /*!
         *  Replace expression tokens that uniquely name a parameter with that parameter's id.
         *  Added: 06.11.2026
         *
         *  Tokens are split on the same boundaries as ExpressionFormatter. Operators and
         *  unknown words are copied through unchanged.
         *
         *      @param [in] expression  Stored f(x) text.
         *
         *      @return The expression with unique names rewritten to ids.
         */
        QString ResolveUniqueParameterNames(QString const& expression) const;

        /*!
         *  List that owns configurable element values for this row.
         *  Added: 06.11.2026
         *
         *  Module Parameter rows use the view-configuration list. Other rows, and an
         *  invalid index, use the component instance list.
         *
         *      @param [in] index   Row being edited. Invalid index selects the instance list.
         *
         *      @return The list that already stores this row's configurable element value.
         */
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > >
            ConfigurableElementListForRow(QModelIndex const& index) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The configurable element finder.
        QSharedPointer<ConfigurableElementFinder> elementFinder_;

        //! Component instance configurable element values. New component-parameter f(x) values are appended here. Added: 06.11.2026
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > _InstanceConfigurableElementValues;

        //! View-configuration configurable element values. New module-parameter f(x) values are appended here. Added: 06.11.2026
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > _ViewConfigurableElementValues;
    };

}; // end of 'namespace AL_UI'


