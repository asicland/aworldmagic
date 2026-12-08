//-----------------------------------------------------------------------------
// File: KactusAttributeEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 23.6.2011
//
// Description:
// Attribute editor for Kactus 2 -specific base attributes.
//-----------------------------------------------------------------------------

#include <UI/BuildOptionsH.h>




namespace AL_UI
{
    class TagContainer;
    //-----------------------------------------------------------------------------
    //! KactusAttributeEditor class.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT KactusAttributeEditor : public QGroupBox
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         */
        KactusAttributeEditor(QWidget* parent);

        /*!
         *  Destructor.
         */
        virtual ~KactusAttributeEditor();

        /*!
         *  Hides the editable attributes.
         */
        void hideAttributes();

        /*!
         *  Sets the given attributes as selected.
         *
         *      @param [in] prodHier    Product hierarchy.
         *      @param [in] firmness	Firmness.
         *      @param [in] tags        Document tags.
         */
        void setAttributes(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
            QVector<AL_IPXACTModels::TagData> tags);

        /*!
         *  Sets the implementation visible with the given value.
         *
         *      @param [in] implementation Implementation.
         */
        void setImplementation(AL_IPXACTModels::KactusAttribute::Implementation implementation);
        
        /*!
         *  Returns the selected product hierarchy.
         */
        AL_IPXACTModels::KactusAttribute::ProductHierarchy getProductHierarchy() const;

        /*!
         *  Returns the selected firmness.
         */
        AL_IPXACTModels::KactusAttribute::Firmness getFirmness() const;

        /*!
         *  Get document tags.
         *
         *      @return Document tags.
         */
        QVector<AL_IPXACTModels::TagData> getTags() const;

    signals:
        //! Signaled when the attributes have changed.
        void contentChanged();

        //! Signaled when the product hierarchy attribute has changed.
        void productHierarchyChanged();

    private:
        // Disable copying.
        KactusAttributeEditor(KactusAttributeEditor const& rhs);
        KactusAttributeEditor& operator=(KactusAttributeEditor const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Product hierarchy label.
        QLabel* prodHierLabel_;

        //! Product hierarchy combo box.
        QComboBox* prodHierCombo_;

        //! Firmness label.
        QLabel* firmnessLabel_;

        //! Firmness combo box.
        QComboBox* firmnessCombo_;

        //! Implementation label.
        QLabel* implementationLabel_;

        //! Label for the implementation value.
        QLabel* implementationValue_;

        //! Editor for document tags.
        TagContainer* tagEditor_;
    };

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------


