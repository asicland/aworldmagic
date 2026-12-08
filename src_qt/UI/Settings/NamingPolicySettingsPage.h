//-----------------------------------------------------------------------------
// File: NamingPolicySettingsPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 13.6.2011
//
// Description:
// settings property page for specifying naming policies.
//-----------------------------------------------------------------------------

#pragma once

#include "SettingsPage.h"





namespace AL_UI
{
    class SnippetTextEdit;
    class ListManager;
};

namespace AL_UI2
{
    //-----------------------------------------------------------------------------
    //! NamingPolicySettingsPage class.
    //-----------------------------------------------------------------------------
    class NamingPolicySettingsPage : public SettingsPage
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in/out] settings The settings store.
         */
        NamingPolicySettingsPage(QSettings& settings);

        /*!
         *  Destructor.
         */
        virtual ~NamingPolicySettingsPage() = default;

        // Disable copying.
        NamingPolicySettingsPage(NamingPolicySettingsPage const& rhs) = delete;
        NamingPolicySettingsPage& operator=(NamingPolicySettingsPage const& rhs) = delete;

        /*!
         *  Applies the changes that were done in the page.
         */
        virtual void apply() override final;

    private slots:
        /*!
         *  Updates the widget contents according to the new category selection.
         *
         *      @param [in] index The category index.
         */
        void onCategoryChanged(int index);

        /*!
         *  Saves the values of the currently selected category.
         */
        void saveCurrentValues();

    private:

        //-----------------------------------------------------------------------------
        //! Policy type enumeration.
        //-----------------------------------------------------------------------------
        enum PolicyType
        {
            POLICY_ENUMERATION = 0,
            POLICY_FORMAT
        };

        //-----------------------------------------------------------------------------
        //! Policy category structure.
        //-----------------------------------------------------------------------------
        struct PolicyCategory
        {
            QString key;            //!< The name of the settings key.
            QString name;           //!< The name of the policy category.
            PolicyType type;        //!< The policy type for the category.
            QStringList values;     //!< The allowed value(s) for the policy.
            QStringList magicWords; //!< Available magic words. Only relevant if policy type is POLICY_FORMAT.

            /*!
             *  Constructor.
             */
            explicit PolicyCategory(QString const& key, QString const& name, PolicyType type)
                : key(key),
                  name(name),
                  type(type),
                  values()
            {
            }
        };

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Policy categories data.
        QList<PolicyCategory> categories_;

        //! The index of the currently selected category.
        int curCategoryIndex_;

        //! Element selection combo box.
        QComboBox* categoryCombo_;

        //! Label for suggested names.
        QLabel* valuesLabel_;

        //! Suggested names list edit.
        AL_UI::ListManager* valuesList_;

        //! Label for naming format edit.
        QGroupBox* formatGroup_;

        //! Text box for naming format.
        AL_UI::SnippetTextEdit* formatEdit_;
    };

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

