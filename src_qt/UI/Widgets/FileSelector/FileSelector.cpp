//-----------------------------------------------------------------------------
// File: FileSelector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.6.2013
//
// Description:
// Used to select one file from the component's file sets.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include "FileSelector.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: fileselector::FileSelector()
    // Changed: 10.09.2026 — MetroComboBox base; drive the inner QComboBox.
    //-----------------------------------------------------------------------------
    FileSelector::FileSelector( QSharedPointer<AL_IPXACTModels::Component> component, QWidget *parent ):
    MetroComboBox(parent),
        component_(component),
        filters_()
    {
        Q_ASSERT(component_);

        SetClearButton(false);
        ComboBox()->setEditable(false);

        connect(ComboBox(), SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: fileselector::~FileSelector()
    //-----------------------------------------------------------------------------
    FileSelector::~FileSelector()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: FileSelector::addFilter()
    //-----------------------------------------------------------------------------
    void FileSelector::addFilter( const QString& suffix )
    {
        if (suffix.isEmpty())
        {
            return;
        }

        // add the new filter
        filters_.append(suffix);

        // and refresh the combo box to display changes
        refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSelector::clearFilters()
    //-----------------------------------------------------------------------------
    void FileSelector::clearFilters()
    {
        filters_.clear();
        refresh();
    }

    //-----
    // Function: FileSelector::SetComponentXmlPath()
    // Date: 10.09.2026
    // Base path so combo items show absolute paths (Import from RTL).
    //-----
    void FileSelector::SetComponentXmlPath(QString const& componentXmlPath)
    {
        _ComponentXmlPath = componentXmlPath;
        refresh();
    }

    //-----
    // Function: FileSelector::addItem()
    // Date: 10.09.2026
    //-----
    void FileSelector::addItem(QString const& text)
    {
        ComboBox()->addItem(text);
    }

    //-----
    // Function: FileSelector::count()
    // Date: 10.09.2026
    //-----
    int FileSelector::count() const
    {
        return ComboBox()->count();
    }

    //-----
    // Function: FileSelector::itemText()
    // Date: 10.09.2026
    //-----
    QString FileSelector::itemText(int index) const
    {
        return ComboBox()->itemText(index);
    }

    //-----------------------------------------------------------------------------
    // Function: fileselector::refresh()
    // Changed: 10.09.2026 — Operate on ComboBox() after MetroComboBox rebase.
    //-----------------------------------------------------------------------------
    void FileSelector::refresh()
    {
        QComboBox* combo = ComboBox();
        disconnect(combo, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)));

        // the file which is currently selected
        QString previouslySelected = combo->currentText();

        // remove the previous items
        combo->clear();

        // ask component for it's files
        QStringList allFiles = getFileNames(component_);

        // all files that matched filters
        QStringList results;

        // filter the files according to given filters
        foreach (QString filePath, allFiles)
        {
            if (filePath.isEmpty())
            {
                continue;
            }

            if ( filters_.empty() )
            {
                results.append(filePath);
            }
            else
            {
                // if the file suffix is found in the filters
                QFileInfo fileInfo(filePath);
                if (filters_.contains(fileInfo.suffix()))
                {
                    results.append(filePath);
                }
            }
        }
        // add also an empty item
        combo->addItem("");
        combo->addItems(results);

        int index = combo->findText(previouslySelected);

        // if the item is not found
        if (index < 0)
        {
            // select the empty file
            index = 0;
        }

        combo->setCurrentIndex(index);

        connect(combo, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: fileselector::selectFile()
    // Changed: 10.09.2026 — Operate on ComboBox() after MetroComboBox rebase.
    //-----------------------------------------------------------------------------
    void FileSelector::selectFile( const QString& filePath )
    {
        QComboBox* combo = ComboBox();
        disconnect(combo, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)));

        int index = combo->findText(filePath);

        // if the item is not found
        if (index < 0)
        {
            // select the empty file
            index = 0;
        }

        combo->setCurrentIndex(index);

        connect(combo, SIGNAL(currentIndexChanged(int)), this, SLOT(onIndexChange(int)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: fileselector::onIndexChange()
    // Changed: 10.09.2026 — Read item text from ComboBox().
    //-----------------------------------------------------------------------------
    void FileSelector::onIndexChange( int newIndex )
    {
        // Find the text for the index.
        QString filePath = ComboBox()->itemText(newIndex);

        // Find corresponding IP-XACT objects.
        QSharedPointer<AL_IPXACTModels::FileSet> fileSet = fileSets_[filePath];

        // Emit signal with complete data.
        emit fileSelected(filePath,fileSet);
    }

    //-----------------------------------------------------------------------------
    // Function: fileselector::getFileNames()
    // Changed: 10.09.2026 — Index and list absolute paths when component XML path is set.
    //-----------------------------------------------------------------------------
    QStringList FileSelector::getFileNames(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        QStringList fileNames;
        fileSets_.clear();

        foreach (QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *component->getFileSets())
        {
            foreach (QSharedPointer<AL_IPXACTModels::File> file, *fileSet->getFiles())
            {
                QString const storedName = file->name();
                // Prefer absolute display path relative to the component XML. Changed: 10.09.2026
                QString displayPath = storedName;
                if (!storedName.isEmpty() && !QFileInfo(storedName).isAbsolute() && !_ComponentXmlPath.isEmpty())
                {
                    displayPath = General::getAbsolutePath(_ComponentXmlPath, storedName);
                }
                fileSets_[displayPath] = fileSet;
                fileNames.append(displayPath);
            }
        }

        return fileNames;
    }

}; // end of 'namespace AL_UI'
