//-----------------------------------------------------------------------------
// File: InstantiationConfigurableElementEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.09.2017
//
// Description:
// Editor for configurable elements of a single category.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Common/ComponentInstanceEditor/ConfigurableElementEditor.h>
#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsModel.h>

class ConfigurableElementFinder;



class ConfigurableElementValue;

namespace AL_UI
{
    class ConfigurableElementsFilter;

    //-----------------------------------------------------------------------------
    //! Editor for configurable elements of a single category.
    //-----------------------------------------------------------------------------
    class InstantiationConfigurableElementEditor : public ConfigurableElementEditor
    {
        Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
	     *      @param [in] elementFinder       The finder for the configurable element values.
	     *      @param [in] parameterFinder     The finder for configurable elements and top parameters.
	     *      @param [in] elementFormatter    Formats referencing expressions in configurable elements.
	     *      @param [in] parameterFormatter  Formats referencing expressions in component instance.
	     *      @param [in] elementParser       Solves expressions in configurable elements.
	     *      @param [in] parameterParser     Solves expressions in default values (component instance).
	     *      @param [in] completionModel     The completion model for selecting parameter references.
	     *      @param [in] parent              The parent widget.
	     */
        InstantiationConfigurableElementEditor(QSharedPointer<ConfigurableElementFinder> elementFinder,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> elementFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> parameterFormatter,
            QSharedPointer<AL_KactusAPI::ExpressionParser> elementParser, QSharedPointer<AL_KactusAPI::ExpressionParser> parameterParser,
            QAbstractItemModel* completionModel, QWidget* parent);

	    //! The destructor.
        virtual ~InstantiationConfigurableElementEditor() = default;

	    /*!
         *  Clear the editor from all data.
	     */
	    void clear();

        /*!
         *  Setup the configurable element values for the model.
         *
         *      @param [in] containerName   Name of the item containing the parameters.
         *      @param [in] parameters      List of the selected parameters.
         *      @param [in] storedElements  List of the stored configurable element values.
         */
        void setParameters(QString const& containerName, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > storedElements);

    private slots:

        /*!
         *  Handle the element removal.
         *
         *      @param [in] elementID   ID of the parameter referenced by the removed configurable element.
         *      @param [in] elementRow  Index row of the removed configurable element.
         */
        void sendSignalForElementRemoval(QString const& elementID,  int elementRow);

    private:

        //! No copying.	No assignment.
	    InstantiationConfigurableElementEditor(const InstantiationConfigurableElementEditor& other);
	    InstantiationConfigurableElementEditor& operator=(const InstantiationConfigurableElementEditor& other);

	    //! The model to edit the configurable elements of a design instantiation.
        ConfigurableElementsModel* model_;

        //! The used configurable element finder.
        QSharedPointer<ConfigurableElementFinder> elementFinder_;

        //! The filter for the configurable element values.
        ConfigurableElementsFilter* filter_;
    };

}; // end of 'namespace AL_UI'

