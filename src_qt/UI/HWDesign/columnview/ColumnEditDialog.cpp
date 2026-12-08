#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ColumnEditDialog.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 15.4.2011
//
// Description:
// Dialog for editing diagram column properties.
//-----------------------------------------------------------------------------

#include "ColumnEditDialog.h"




namespace
{
    const unsigned int ALLOWED_ITEMS[AL_IPXACTModels::ColumnTypes::CUSTOM] = 
    {
        AL_IPXACTModels::ColumnTypes::INTERFACE,                             //<! For COLUMN_CONTENT_IO.
        AL_IPXACTModels::ColumnTypes::CHANNEL | AL_IPXACTModels::ColumnTypes::BRIDGE,     //<! For COLUMN_CONTENT_BUSES.
        AL_IPXACTModels::ColumnTypes::COMPONENT,                             //<! For COLUMN_CONTENT_COMPONENTS.
        AL_IPXACTModels::ColumnTypes::COMPONENT                              //<! For COLUMN_CONTENT_MEMORY.
    };

    const QString ITEM_NAMES[AL_IPXACTModels::ColumnTypes::TYPE_COUNT] = 
    {
        QObject::tr("Interfaces"),
        QObject::tr("Components"),
        QObject::tr("Channels"),
        QObject::tr("Bridges")        
    };
}

namespace AL_UI
{


    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::ColumnEditDialog()
    //-----------------------------------------------------------------------------
    ColumnEditDialog::ColumnEditDialog(QWidget* parent, bool sw, GraphicsColumn const* column)
        : QDialog(parent), 
          layout_(new QVBoxLayout(this)), 
          nameLabel_(new QLabel(tr("Name:"), this)), 
          nameEdit_(new QLineEdit(this)),
          typeLabel_(new QLabel(tr("Type:"), this)), 
          typeCombo_(new QComboBox(this)),
          allowedItemsGroup_(new QGroupBox(tr("Allowed Items"), this)),       
          buttons_(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, this)),
          column_(column),
          types_()
    {
        setupLayout(sw);
        initializeTypes(sw);

        // Fill the fields with the data from the column, if given.
        if (column_ != 0)
        {
            setWindowTitle(tr("Edit Column"));
            nameEdit_->setText(column_->name());
            setAllowedItems(column_->getColumnDesc()->getAllowedItems());

            QString typeName = types_.key(column_->getContentType(), tr("IO"));
            typeCombo_->setCurrentIndex(typeCombo_->findText(typeName));
        }
        else
        {
            setWindowTitle(tr("Add Column"));
            setAllowedItems(AL_IPXACTModels::ColumnTypes::NONE);
            typeCombo_->setCurrentIndex((typeCombo_->findText(tr("IO"))));
        }

        onTypeChange(typeCombo_->currentText());

        connect(typeCombo_, SIGNAL(currentTextChanged(QString const&)), this, SLOT(onTypeChange(QString const&)));
        connect(buttons_, SIGNAL(accepted()), this, SLOT(accept()));
        connect(buttons_, SIGNAL(rejected()), this, SLOT(reject()));
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::~ColumnEditDialog()
    //-----------------------------------------------------------------------------
    ColumnEditDialog::~ColumnEditDialog()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::hideContentSettings()
    //-----------------------------------------------------------------------------
    void ColumnEditDialog::hideContentSettings()
    {
        typeLabel_->hide();
        typeCombo_->hide();
        allowedItemsGroup_->hide();

        layout_->activate();
        setFixedSize(sizeHint());
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::onTypeChange()
    //-----------------------------------------------------------------------------
    void ColumnEditDialog::onTypeChange(QString const& type)
    {
        // Convert the index to a column content type.
        AL_IPXACTModels::ColumnTypes::ColumnContentType contentType = types_.value(type, AL_IPXACTModels::ColumnTypes::CUSTOM);
    
        // Set enabled/disabled based on the content type.
        for (int i = 0; i < AL_IPXACTModels::ColumnTypes::TYPE_COUNT; ++i)
        {
            itemCheckBoxes_[i]->setEnabled(contentType == AL_IPXACTModels::ColumnTypes::CUSTOM);
        }

        if (contentType != AL_IPXACTModels::ColumnTypes::CUSTOM)
        {
            setAllowedItems(ALLOWED_ITEMS[contentType]);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::setAllowedItems()
    //-----------------------------------------------------------------------------
    void ColumnEditDialog::setAllowedItems(unsigned int allowedItems)
    {
        for (int i = 0; i < AL_IPXACTModels::ColumnTypes::TYPE_COUNT; ++i)
        {
            // Set the checked states based on the corresponding flag.
            itemCheckBoxes_[i]->setChecked((1 << i) & allowedItems);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::name()
    //-----------------------------------------------------------------------------
    QString ColumnEditDialog::name() const
    {
        return nameEdit_->text();
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::getContentType()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::ColumnTypes::ColumnContentType ColumnEditDialog::getContentType() const
    {
        // Convert the index to a column content type.   
        QString type = typeCombo_->currentText();
        return types_.value(type, AL_IPXACTModels::ColumnTypes::CUSTOM);
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::getAllowedItems()
    //-----------------------------------------------------------------------------
    unsigned int ColumnEditDialog::getAllowedItems() const
    {
        unsigned int allowedItems = AL_IPXACTModels::ColumnTypes::NONE;

        for (int i = 0; i < AL_IPXACTModels::ColumnTypes::TYPE_COUNT; ++i)
        {
            allowedItems |= (itemCheckBoxes_[i]->isChecked() << i);
        }

        return allowedItems;
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::accept()
    //-----------------------------------------------------------------------------
    void ColumnEditDialog::accept()
    {
        if (column_ != 0 && !column_->isAllowedItemsValid(getAllowedItems()))
        {
            QMessageBox msgBox(QMessageBox::Critical, QCoreApplication::applicationName(),
                tr("The column contains items that would not be allowed in the new column configuration." 
                "Please delete the items of the unallowed type before changing the column configuration."),
                QMessageBox::Ok, (QWidget*)parent());
            msgBox.exec();
            return;
        }

        QDialog::accept();
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::initializeTypes()
    //-----------------------------------------------------------------------------
    void ColumnEditDialog::initializeTypes(bool sw)
    {
        types_.insert(tr("IO"), AL_IPXACTModels::ColumnTypes::IO);
        types_.insert(tr("Components"), AL_IPXACTModels::ColumnTypes::COMPONENTS);

        if (!sw)
        {
            types_.insert(tr("Buses"), AL_IPXACTModels::ColumnTypes::BUSES);
            types_.insert(tr("Memory"), AL_IPXACTModels::ColumnTypes::MEMORY);
            types_.insert(tr("Custom"), AL_IPXACTModels::ColumnTypes::CUSTOM);
        }

        foreach(QString typeName, types_.keys())
        {
            typeCombo_->addItem(typeName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ColumnEditDialog::setupLayout()
    //-----------------------------------------------------------------------------
    void ColumnEditDialog::setupLayout(bool sw)
    {
        layout_->addWidget(nameLabel_);
        layout_->addWidget(nameEdit_);
        layout_->addWidget(typeLabel_);
        layout_->addWidget(typeCombo_);

        // Create the allowed items group box and check boxes.
        QVBoxLayout* itemLayout = new QVBoxLayout(allowedItemsGroup_);

        for (int i = 0; i < AL_IPXACTModels::ColumnTypes::TYPE_COUNT; ++i)
        {
            itemCheckBoxes_[i] = new QCheckBox(ITEM_NAMES[i], allowedItemsGroup_);
            itemLayout->addWidget(itemCheckBoxes_[i]);
        }

        allowedItemsGroup_->setVisible(!sw);

        layout_->addWidget(allowedItemsGroup_);
        layout_->addWidget(buttons_);

        setFixedSize(sizeHint());
    }

}; // end of 'namespace AL_UI'