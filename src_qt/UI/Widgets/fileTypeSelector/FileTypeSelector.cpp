#include <UI/BuildOptions.h>
/* 
 *	Created on:	3.4.2013
 *	Author:		Antti Kamppi
 *	File name:	FileTypeSelector.cpp
 *	Project:		Kactus 2
*/

#include "FileTypeSelector.h"



namespace AL_UI
{

    FileTypeSelector::FileTypeSelector(QWidget *parent):
    QComboBox(parent) {

        setEditable(true);

        connect(this, SIGNAL(currentTextChanged(const QString&)),
            this, SLOT(onFileChange(const QString&)), Qt::UniqueConnection);
    }

    FileTypeSelector::~FileTypeSelector() {
    }

    void FileTypeSelector::refresh() {
        disconnect(this, SIGNAL(currentTextChanged(const QString&)),
            this, SLOT(onFileChange(const QString&)));

        // remove the previous items
        clear();

        // read the possible file types from the settings
        QSettings settings;

        settings.beginGroup("FileTypes");
        QStringList typeNames = settings.childGroups();
        settings.endGroup();

        // sort the names alphabetically
        typeNames.sort(Qt::CaseInsensitive);

        // add the specified types to the combo box list
        addItems(typeNames);

        connect(this, SIGNAL(currentTextChanged(const QString&)),
            this, SLOT(onFileChange(const QString&)), Qt::UniqueConnection);
    }

    void FileTypeSelector::selectFileType( const QString& fileType ) {
        disconnect(this, SIGNAL(currentTextChanged(const QString&)),
            this, SLOT(onFileChange(const QString&)));

        int index = findText(fileType);

        // if the item is not found
        if (index < 0) {
            addItem(fileType);
            index = count() - 1;
        }

        setCurrentIndex(index);

        connect(this, SIGNAL(currentTextChanged(const QString&)),
            this, SLOT(onFileChange(const QString&)), Qt::UniqueConnection);
    }

    void FileTypeSelector::onFileChange( const QString& fileType ) {
        emit fileTypeSelected(fileType);
    }

}; // end of 'namespace AL_UI'
