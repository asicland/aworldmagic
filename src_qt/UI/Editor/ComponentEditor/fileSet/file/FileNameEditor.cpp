#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileNameEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 5.2.2011
//
// Description:
// FileNameEditor is a widget to display the name element in FileSet.
//-----------------------------------------------------------------------------

#include "FileNameEditor.h"





namespace AL_UI
{

    // Changed: 19.10.2026 — Name path label accepts mouse drag selection and Ctrl+C
    // so the displayed file path can be copied to the clipboard.
    //-----------------------------------------------------------------------------
    // Function: FileNameEditor::FileNameEditor()
    //-----------------------------------------------------------------------------
    FileNameEditor::FileNameEditor(std::string const& fileName, AL_KactusAPI::FileInterface* fileInterface, QWidget *parent):
    QGroupBox(tr("File name and location"), parent),
    fileNameLabel_(QString::fromStdString(fileName)),
    descriptionEditor_(this),
    fileName_(fileName),
    fileInterface_(fileInterface)
    {
        setMaximumHeight(150);

        fileNameLabel_.setWordWrap(true);

        // Changed: 19.10.2026 — Plain text plus mouse selection so the Name path
        // can be drag-selected and copied with Ctrl+C. The Name: title stays non-selectable.
        fileNameLabel_.setTextFormat(Qt::PlainText);
        fileNameLabel_.setTextInteractionFlags(Qt::TextSelectableByMouse);

        fileNameLabel_.setToolTip(tr("The name field contains an absolute or relative\n"
            "path to a file name or directory"));

        descriptionEditor_.setToolTip("Set the description for the file");
        descriptionEditor_.setTabChangesFocus(true);

        QFormLayout* topLayout = new QFormLayout(this);
        topLayout->addRow(tr("Name:"), &fileNameLabel_);
        topLayout->addRow(tr("Description:"), &descriptionEditor_);

        connect(&descriptionEditor_, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: FileNameEditor::refresh()
    //-----------------------------------------------------------------------------
    void FileNameEditor::refresh()
    {
        fileNameLabel_.setText(QString::fromStdString(fileName_));

        disconnect(&descriptionEditor_, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()));

        descriptionEditor_.setPlainText(
            QString::fromStdString(fileInterface_->getDescription(fileName_)));

        connect(&descriptionEditor_, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: filenameeditor::onDescriptionChanged()
    //-----------------------------------------------------------------------------
    void FileNameEditor::onDescriptionChanged()
    {
        fileInterface_->setDescription(fileName_, descriptionEditor_.toPlainText().toStdString());
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: filenameeditor::fileRenamed()
    //-----------------------------------------------------------------------------
    void FileNameEditor::fileRenamed(std::string const& newName)
    {
        fileName_ = newName;
    }

}; // end of 'namespace AL_UI'