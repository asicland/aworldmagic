//-----------------------------------------------------------------------------
// File: PropertyValueEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 16.4.2012
//
// Description:
// Editor for property values.
//-----------------------------------------------------------------------------

#pragma once




#include <UI/Views/EditableTableView/EditableTableView.h>

#include "PropertyValueModel.h"
#include "PropertyValueDelegate.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Property value editor.
    //-----------------------------------------------------------------------------
    class PropertyValueEditor : public QGroupBox
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] parent The parent widget.
         */
        PropertyValueEditor(QWidget* parent);

        /*!
         *  Destructor.
         */
        ~PropertyValueEditor();

        /*!
         *  Sets the allowed properties.
         *
         *      @param [in] properties The list of allowed properties.
         */
        void setAllowedProperties(QList< QSharedPointer<AL_IPXACTModels::ComProperty> > properties);

        /*!
         *  Returns the edited data.
         */
        QMap<QString, QString> getData() const;

        //! Disables editing while still enabling scrolling.
        void setLock(bool locked);

    public slots:
        /*!
         *  Sets the data for editing.
         *
         *      @param [in] propertyValue The property values.
         */
        void setData(QMap<QString, QString> const& propertyValues);

    signals:
        //! Emitted when contents of the editor changes.
        void contentChanged();

    private:
        // Disable copying.
        PropertyValueEditor(PropertyValueEditor const& rhs);
        PropertyValueEditor& operator=(PropertyValueEditor const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The table view widget.
        AL_UI_BASE::EditableTableView view_;

        //! The item delegate.
        PropertyValueDelegate delegate_;

        //! \brief The filter to do the sorting of items to display.
        QSortFilterProxyModel filter_;

        //! \brief The model to edit the configurable elements of a component instance.
        PropertyValueModel model_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

