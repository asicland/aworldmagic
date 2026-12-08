//-----------------------------------------------------------------------------
// File: ComponentWizardImportPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Import page for the component wizard.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/wizards/ComponentWizard/InstanceData.h>

namespace AL_IPXACTModels
{
    class Kactus2Value;
    class Kactus2Group;
};

namespace AL_UI
{
    class ImportEditor;

    //-----------------------------------------------------------------------------
    //! Import page for the component wizard.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT ComponentWizardImportPage : public QWizardPage
    {
        Q_OBJECT        
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] component               Pointer to the component being edited.
         *      @param [in] designInterface	    Pointer to the instance which manages the design.
         *      @param [in] libraryInterface	    Pointer to the instance which manages the library.
         *      @param [in] parameterFinder         The parameter finder.
         *      @param [in] expressionFormatter     The expression formatter.
         *      @param [in] busInterface            Interface for accessing bus interfaces.
         *      @param [in] parent                  The parent wizard.
         */
        ComponentWizardImportPage(QSharedPointer<AL_IPXACTModels::Component> component,
                                  AL_KactusAPI::LibraryInterface* designInterface,
                                  AL_KactusAPI::LibraryInterface* libraryInterface,
                                  QSharedPointer <AL_KactusAPI::ComponentParameterFinder> parameterFinder,
                                  QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
                                  AL_KactusAPI::BusInterfaceInterface* busInterface,
                                  QWidget* parent);

        /*!
         *  Destructor.
         */
        ~ComponentWizardImportPage();

        /*!
         *  Returns the ID of the next page.
         */
        virtual int nextId() const;

        /*!
         *  Initialize the page to contain correct files to select the top-vhdl.
         */
        virtual void initializePage();


        /*!
         *  Check if the settings on the page are valid and user can move to next page.
         *
         *      @return True if all settings are valid, otherwise false.
         */
        virtual bool isComplete() const;

    signals:

         //! Emitted when a new component has been imported.
        void componentChanged(QSharedPointer<AL_IPXACTModels::Component>);

        /*!
         *  Increase the number of references to the selected parameter.
         *
         *      @param [in] id      The selected parameter.
         */
        void increaseReferences(QString const& id);

        /*!
         *  Decrease the number of references to the selected parameter.
         *
         *      @param [in] id      The selected parameter.
         */
        void decreaseReferences(QString const& id);

    private slots:

        /*!
         *  Handle the change in imported component.
         *
         *      @param [in] newComponent    The new component.
         */
        void onComponentChange(QSharedPointer<AL_IPXACTModels::Component> newComponent);

    private:
	    // Disable copying.
	    ComponentWizardImportPage(ComponentWizardImportPage const& rhs);
	    ComponentWizardImportPage& operator=(ComponentWizardImportPage const& rhs);
    
        /*!
         *  Get the list of imported instances from the selected component.
         *
         *      @param [in] newComponent    The selected component.
         *
         *      @return List of imported instances from the selected component.
         */
        QVector<InstanceData::instanceData> getVerilogInstancesFromComponent(QSharedPointer<AL_IPXACTModels::Component> newComponent)
            const;

        /*!
         *  Get the list of imported instances from the selected vendor extension.
         *
         *      @param [in] instancesGroup  Extension group for component instances.
         *
         *      @return List of imported instances from the selected extension group.
         */
        QVector<InstanceData::instanceData> getVerilogInstancesFromExtension(
            QSharedPointer<AL_IPXACTModels::Kactus2Group> instancesGroup) const;

        /*!
         *  Get the string for the selected instance parameter.
         *
         *      @param [in] stringID        ID of the selected parameter.
         *      @param [in] extensionGroup  Vendor extension group containing the instance.
         *
         *      @return Instance data matching the ID.
         */
        QString getInstanceString(QString const& stringID, QSharedPointer<AL_IPXACTModels::Kactus2Group> extensionGroup) const;

        /*!
         *  Get the string pairs for the selected instance parameter pair.
         *
         *      @param [in] itemGroupID     ID of the selected item group.
         *      @param [in] itemID          ID of the item pair.
         *      @param [in] extensionGroup  Vendor extension group for the parameter pairs.
         *
         *      @return Parameter pair data for the selected ID.
         */
        QVector<QPair<QString, QString> > getInstanceStringPairs(QString const& itemGroupID, QString const& itemID,
            QSharedPointer<AL_IPXACTModels::Kactus2Group> extensionGroup) const;

        /*!
         *  Get a single value from the selected extension group.
         *
         *      @param [in] valueID         ID of the selected item.
         *      @param [in] extensionGroup  Vendor extension group for the parameter pairs.
         *
         *      @return Value of the selected ID.
         */
        QString getSingleValueFromGroup(QString const& valueID, QSharedPointer<AL_IPXACTModels::Kactus2Group> extensionGroup) const;

	    //-----------------------------------------------------------------------------
	    // Data.
	    //-----------------------------------------------------------------------------

	    //! Editor to set the generics and ports.
	    ImportEditor* editor_;
    };

}; // end of 'namespace AL_UI'


