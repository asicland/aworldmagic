#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: EnumerationEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 20.01.2023
//
// Description:
// Editor for enumerations.
//-----------------------------------------------------------------------------

#include "EnumerationEditor.h"

#include <UI/Widgets/EnumCollectionEditor/EnumCollectionEditor.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: EnumerationEditor::EnumerationEditor()
    // Changed: 29.10.2026 — Object name EnumerationEditor so Accept/Cancel QSS
    // can override the global QPushButton minimum size.
    //-----------------------------------------------------------------------------
    EnumerationEditor::EnumerationEditor(bool hideCheckAll, QWidget* parent):
    QFrame(parent),
        enumCollectionEditor_(new EnumCollectionEditor(this)),
        selectAllCheck_(new QCheckBox("All"))
    {
        if (hideCheckAll)
        {
            selectAllCheck_->hide();
        }

        selectAllCheck_->setToolTip("Select / deselect all");

        selectAllCheck_->setTristate(true);

        // Changed: 29.10.2026 — Scope compact Accept/Cancel rules in awm-metro-base.qss.
        setObjectName(QStringLiteral("EnumerationEditor"));

        setFrameStyle(QFrame::StyledPanel);
        setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_NoMousePropagation);
        setAutoFillBackground(true);

        setupLayout();

        connect(enumCollectionEditor_, SIGNAL(itemStateChanged(Qt::CheckState)), this, SLOT(onChangeCheckAllState(Qt::CheckState)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: EnumerationEditor::setupLayout()
    // Changed: 29.10.2026 — Put Accept/Cancel on the row under "All", at half
    // the Metro button width and two thirds of its height, with a bottom gap.
    //-----------------------------------------------------------------------------
    void EnumerationEditor::setupLayout()
    {
        enumCollectionEditor_->setContentsMargins(0, 0, 0, 0);

        QScrollArea* scrollingWidget = new QScrollArea();
        scrollingWidget->setWidgetResizable(true);
        scrollingWidget->setWidget(enumCollectionEditor_);
        scrollingWidget->setFrameShape(QFrame::NoFrame);
        scrollingWidget->setContentsMargins(0, 0, 0, 0);

        connect(selectAllCheck_, SIGNAL(clicked(bool)), this, SLOT(onCheckAllStateChange(bool)), Qt::UniqueConnection);

        // Half of QPushButton min-width 100px, two thirds of min-height 28px. Added: 29.10.2026
        const QSize enumerationButtonSize(50, 19);
        // Check and cross marks centered inside the 19px button. Added: 29.10.2026
        const QSize enumerationIconSize(14, 14);

        QPushButton* okButton = new QPushButton();
        okButton->setObjectName(QStringLiteral("EnumerationAcceptButton"));
        okButton->setIcon(QIcon(":/resources/Res/checkMark.png"));
        okButton->setIconSize(enumerationIconSize);
        okButton->setFixedSize(enumerationButtonSize);
        okButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        okButton->setToolTip("Accept");

        QPushButton* cancelButton = new QPushButton();
        cancelButton->setObjectName(QStringLiteral("EnumerationCancelButton"));
        cancelButton->setIcon(QIcon(":/resources/Res/grey_cross.png"));
        cancelButton->setIconSize(enumerationIconSize);
        cancelButton->setFixedSize(enumerationButtonSize);
        cancelButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        cancelButton->setToolTip("Cancel");

        connect(okButton, SIGNAL(clicked()), this, SIGNAL(finishEditing()), Qt::UniqueConnection);
        connect(cancelButton, SIGNAL(clicked()), this, SIGNAL(cancelEditing()), Qt::UniqueConnection);

        // Changed: 29.10.2026 — "All" stays on its own row above the buttons.
        QHBoxLayout* allLayout = new QHBoxLayout();
        allLayout->setContentsMargins(0, 0, 0, 0);
        allLayout->addWidget(selectAllCheck_);
        allLayout->addStretch(1);

        // Changed: 29.10.2026 — Accept/Cancel stay right-aligned, one row below "All".
        QHBoxLayout* buttonLayout = new QHBoxLayout();
        buttonLayout->setContentsMargins(0, 0, 0, 0);
        buttonLayout->addStretch(1);
        buttonLayout->addWidget(okButton);
        buttonLayout->addWidget(cancelButton);

        QFrame* line = new QFrame();
        line->setLineWidth(1);
        line->setMidLineWidth(1);
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        line->setContentsMargins(0, 0, 0, 0);

        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        // Popup frame margins. Bottom is replaced so the buttons clear the border. Added: 29.10.2026
        int leftMargin = 0;
        int topMargin = 0;
        int rightMargin = 0;
        int bottomMargin = 0;
        mainLayout->getContentsMargins(&leftMargin, &topMargin, &rightMargin, &bottomMargin);
        // Changed: 29.10.2026 — Keep about 8px between the buttons and the frame bottom border.
        bottomMargin = 8;
        mainLayout->setContentsMargins(leftMargin, topMargin, rightMargin, bottomMargin);
        mainLayout->addWidget(scrollingWidget, 10);
        mainLayout->addWidget(line);
        mainLayout->addLayout(allLayout, 0);
        mainLayout->addLayout(buttonLayout, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: EnumerationEditor::onCheckAllStateChange()
    //-----------------------------------------------------------------------------
    void EnumerationEditor::onCheckAllStateChange(bool newState)
    {
        if (newState == true)
        {
            selectAllCheck_->setChecked(true);
            selectAllCheck_->repaint();
        }

        enumCollectionEditor_->changeStatesOfAllItems(newState);
    }

    //-----------------------------------------------------------------------------
    // Function: EnumerationEditor::onChangeCheckAllState()
    //-----------------------------------------------------------------------------
    void EnumerationEditor::onChangeCheckAllState(Qt::CheckState newState)
    {
        selectAllCheck_->setCheckState(newState);
        selectAllCheck_->repaint();
    }

    //-----------------------------------------------------------------------------
    // Function: EnumerationEditor::getSelectedItems()
    //-----------------------------------------------------------------------------
    QStringList EnumerationEditor::getSelectedItems() const
    {
        return enumCollectionEditor_->getSelectedItems();
    }

    //-----------------------------------------------------------------------------
    // Function: EnumerationEditor::setupItems()
    //-----------------------------------------------------------------------------
    void EnumerationEditor::setupItems(QStringList const& availableItems, QStringList const& exclusiveItems, QStringList const& selectedItems)
    {
        int includedItemCount = 0;

        foreach(QString const& name, availableItems)
        {
            bool nameIsSelected = selectedItems.contains(name);
            if (nameIsSelected)
            {
                includedItemCount++;
            }

            bool portIsExclusive = false;
            if (exclusiveItems.contains(name))
            {
                portIsExclusive = true;
            }

            enumCollectionEditor_->addItem(name, portIsExclusive, nameIsSelected);
        }

        Qt::CheckState selectAllState = Qt::PartiallyChecked;
        if (includedItemCount == 0)
        {
            selectAllState = Qt::Unchecked;
        }
        else if (includedItemCount == availableItems.size())
        {
            selectAllState = Qt::Checked;
        }

        selectAllCheck_->setCheckState(selectAllState);
    }

}; // end of 'namespace AL_UI'
