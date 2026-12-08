#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: TagDisplay.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 03.09.2019
//
// Description:
// Display for tags.
//-----------------------------------------------------------------------------

#include "TagDisplay.h"





#include <UI/Widgets/colorBox/ColorBox.h>

#include <UI/Widgets/tagEditor/TagLabel.h>
#include <UI/Widgets/tagEditor/TagCompleterModel.h>





namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: TagDisplay::TagDisplay()
//-----------------------------------------------------------------------------
TagDisplay::TagDisplay(TagLabel* tagLabel, QWidget* parent /* = 0 */):
    QFrame(parent),
    colorButton_(),
    okButton_(new QPushButton(QIcon(QStringLiteral(":/resources/Res/checkMark.png")), QLatin1String(""), this)),
    deleteButton_(new QPushButton(QIcon(QStringLiteral(":/resources/Res/cross.png")), QLatin1String(""), this)),
    editedLabel_(tagLabel)
{
        // Changed: 28.08.2026 — Compact TagDisplay chrome so AwmTheme QPushButton min-size
        // and QWidget background do not stretch the inline editor.
        setObjectName(QStringLiteral("TagDisplay"));
        setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
        setAttribute(Qt::WA_StyledBackground, true);
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::setupNameEditor()
//-----------------------------------------------------------------------------
void TagDisplay::setupEditors(QWidget* nameEditor)
{
        int editorHeight = 19;
        nameEditor->setFixedHeight(editorHeight);
        nameEditor->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        int smallButtonWidth = 20;
        // Changed: 28.08.2026 — TagAcceptButton / TagDeleteButton are 20x19 so QSS can
        // override the global QPushButton min-width: 100px.
        auto setupSmallButton = [smallButtonWidth, editorHeight](QPushButton* button, QString const& objectName)
        {
            button->setObjectName(objectName);
            button->setFlat(true);
            button->setFocusPolicy(Qt::NoFocus);
            button->setFixedSize(smallButtonWidth, editorHeight);
            button->setIconSize(QSize(12, 12));
            button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            button->adjustSize();
        };
        setupSmallButton(okButton_, QStringLiteral("TagAcceptButton"));
        setupSmallButton(deleteButton_, QStringLiteral("TagDeleteButton"));

        colorButton_ = new ColorBox(QSize(smallButtonWidth, editorHeight), this);

        colorButton_->setToolTip(QLatin1String("Select Color"));
        okButton_->setToolTip(QLatin1String("Ok"));
        deleteButton_->setToolTip(QLatin1String("Delete Tag"));

        colorButton_->setColor(editedLabel_->palette().color(QPalette::Window));
        colorButton_->update();

        setupLayout(nameEditor);
        connectSignals();

        setFrameStyle(QFrame::Panel);
        setLineWidth(1);
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::setupLayout()
//-----------------------------------------------------------------------------
void TagDisplay::setupLayout(QWidget* nameEditor)
{
        QHBoxLayout* editorLayout = new QHBoxLayout(this);
        editorLayout->setContentsMargins(1, 1, 1, 1);
        editorLayout->setSpacing(1);
        // Changed: 28.08.2026 — Shrink the frame to the name+color+ok+delete contents.
        editorLayout->setSizeConstraint(QLayout::SetFixedSize);

        editorLayout->addWidget(nameEditor);
        editorLayout->addWidget(colorButton_);
        editorLayout->addWidget(okButton_);
        editorLayout->addWidget(deleteButton_);
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::connectSignals()
// Changed: 28.08.2026 — Connect the Kactus-style Ok (checkMark) button to onAcceptChanges().
//-----------------------------------------------------------------------------
void TagDisplay::connectSignals()
{
        connect(okButton_, SIGNAL(clicked()), this, SLOT(onAcceptChanges()), Qt::UniqueConnection);
        connect(deleteButton_, SIGNAL(clicked()), this, SLOT(onDeleteItem()), Qt::UniqueConnection);
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::completerColorChange()
//-----------------------------------------------------------------------------
void TagDisplay::completerColorChange(QColor const& newColor)
{
        colorButton_->setColor(newColor);
        colorButton_->update();
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::onAcceptChanges()
//-----------------------------------------------------------------------------
void TagDisplay::onAcceptChanges()
{
        QString newName = getNewName();
        if (!newName.isEmpty())
        {
            editedLabel_->setText(newName);
        }

        // Changed: 28.08.2026 — Apply chip color through stylesheet+palette, not palette only.
        editedLabel_->ApplyChipColor(colorButton_->getColor());

        emit acceptChanges(editedLabel_, this);
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::onDeleteItem()
//-----------------------------------------------------------------------------
void TagDisplay::onDeleteItem()
{
        emit deleteItem(editedLabel_, this);
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::focusOutEvent()
//-----------------------------------------------------------------------------
void TagDisplay::focusOutEvent(QFocusEvent* /*event*/)
{
        if ((QApplication::focusWidget() && QApplication::focusWidget()->parentWidget() == this) ||
            (QApplication::activeWindow() && QApplication::activeWindow()->parentWidget() == this))
        {
            return;
        }
        else
        {
            onAcceptChanges();
        }
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::eventFilter()
//-----------------------------------------------------------------------------
bool TagDisplay::eventFilter(QObject *watched, QEvent *event)
{
        if (event->type() == QEvent::FocusOut)
        {
            focusOutEvent(dynamic_cast<QFocusEvent*>(event));
            return true;
        }
        else
        {
            return QFrame::eventFilter(watched, event);
        }
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::keyPressEvent()
//-----------------------------------------------------------------------------
void TagDisplay::keyPressEvent(QKeyEvent *event)
{
        QFrame::keyPressEvent(event);

        if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
        {
            onAcceptChanges();
        }
        else if (event->key() == Qt::Key_Escape)
        {
            emit acceptChanges(editedLabel_, this);
        }
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::getColorButton()
//-----------------------------------------------------------------------------
ColorBox* TagDisplay::getColorButton()
{
        return colorButton_;
    }

//-----------------------------------------------------------------------------
// Function: TagDisplay::getEditedLabel()
//-----------------------------------------------------------------------------
TagLabel* TagDisplay::getEditedLabel() const
{
        return editedLabel_;
    }

}; // end of 'namespace AL_UI'
