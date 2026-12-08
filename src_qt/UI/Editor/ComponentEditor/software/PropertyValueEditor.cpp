#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PropertyValueEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 16.4.2012
//
// Description:
// Editor for property values.
//-----------------------------------------------------------------------------



#include "PropertyValueEditor.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PropertyValueEditor::PropertyValueEditor()
    //-----------------------------------------------------------------------------
    PropertyValueEditor::PropertyValueEditor(QWidget* parent)
        : QGroupBox(tr("Property values"), parent),
          view_(this),
          delegate_(this),
          filter_(this),
          model_(this)
    {
        // Set the model source and other options for the view.
        filter_.setSourceModel(&model_);

        view_.setModel(&filter_);
        view_.setSortingEnabled(true);
        view_.setItemsDraggable(false);
        view_.setItemDelegate(&delegate_);

        QHBoxLayout* layout = new QHBoxLayout(this);
        layout->addWidget(&view_);

        connect(&model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &PropertyValueModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &PropertyValueModel::onRemoveItem, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: PropertyValueEditor::~PropertyValueEditor()
    //-----------------------------------------------------------------------------
    PropertyValueEditor::~PropertyValueEditor()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: PropertyValueEditor::setAllowedProperties()
    //-----------------------------------------------------------------------------
    void PropertyValueEditor::setAllowedProperties(QList< QSharedPointer<AL_IPXACTModels::ComProperty> > properties)
    {
        delegate_.setAllowedProperties(properties);
        model_.setAllowedProperties(properties);
    }

    //-----------------------------------------------------------------------------
    // Function: PropertyValueEditor::setData()
    //-----------------------------------------------------------------------------
    void PropertyValueEditor::setData(QMap<QString, QString> const& propertyValues)
    {
        model_.setData(propertyValues);
    }

    //-----------------------------------------------------------------------------
    // Function: PropertyValueEditor::getData()
    //-----------------------------------------------------------------------------
    QMap<QString, QString> PropertyValueEditor::getData() const
    {
        return model_.getData();
    }

    //-----------------------------------------------------------------------------
    // Function: PropertyValueEditor::setLock()
    //-----------------------------------------------------------------------------
    void PropertyValueEditor::setLock(bool locked)
    {
        model_.setLock(locked);
    }

}; // end of 'namespace AL_UI'