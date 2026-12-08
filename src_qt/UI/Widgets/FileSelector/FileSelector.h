//-----------------------------------------------------------------------------
// File: FileSelector.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.6.2013
//
// Description:
// Used to select one file from the component's file sets.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/MetroComboBox.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Used to select one file from the component's file sets.
    //! Changed: 10.09.2026 — MetroComboBox shell for floating watermark (Import from RTL).
    //-----------------------------------------------------------------------------
    class FileSelector : public MetroComboBox
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] component   Pointer to the component whose files are selected.
         *      @param [in] parent      Pointer to the owner of the combo box.
         */
        FileSelector(QSharedPointer<AL_IPXACTModels::Component> component, QWidget *parent);
        
        //! The destructor.
        virtual ~FileSelector();

        /*!
         *  Add a file suffix to be used as filter when selecting files to display.
         *
         *      @param [in] suffix  The file suffix to use as filter.
         */
        void addFilter(const QString& suffix);

        /*!
         *  Clear the filters.
         */
        void clearFilters();

        /*!
         * Component XML path used to resolve absolute display paths.
         * Added: 10.09.2026
         *
         * @param [in] componentXmlPath Absolute path to the component XML file.
         */
        void SetComponentXmlPath(QString const& componentXmlPath);

        /*!
         *  Forward to the inner QComboBox (ImportEditor browse path).
         *  Added: 10.09.2026
         */
        void addItem(QString const& text);

        /*!
         *  Inner combo item count. Added: 10.09.2026
         */
        int count() const;

        /*!
         *  Inner combo item text. Added: 10.09.2026
         */
        QString itemText(int index) const;

    public slots:

        //! Refresh the items to be selected in the combo box.
        void refresh();

        /*!
         *  Set the specified file as selected.
         *
         *      @param [in] filePath    The file path of the file to select.
         */
        void selectFile(const QString& filePath);

    signals:

        //! Emitted when a file is selected.
        void fileSelected(const QString& filePath, QSharedPointer<AL_IPXACTModels::FileSet> fileSet);

    private slots:

        //! Handler for selected index changes.
        void onIndexChange(int newIndex);

    private:
        
        /*!
         *  Get the file names.
         *
         *      @param [in] component   The component to search the files from.
         */
        QStringList getFileNames(QSharedPointer<AL_IPXACTModels::Component> component);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! No copying.
        FileSelector(const FileSelector& other);

        //! No assignment.
        FileSelector& operator=(const FileSelector& other);

        //! Pointer to the component containing the files.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! Component XML path for resolving absolute file display paths. Added: 10.09.2026
        QString _ComponentXmlPath;

        //! Contains the file suffixes used to filter file types.
        QStringList filters_;

        //! Contains IP-XACT file sets indexed by the file name/path.
        QMap<QString,QSharedPointer<AL_IPXACTModels::FileSet> > fileSets_;
    };

}; // end of 'namespace AL_UI'

