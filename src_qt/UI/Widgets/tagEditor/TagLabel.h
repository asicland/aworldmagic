//-----------------------------------------------------------------------------
// File: TagLabel.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 14.08.2019
//
// Description:
// The tag label.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

//-----------------------------------------------------------------------------
//! The tag label.
//-----------------------------------------------------------------------------
class TagLabel : public QLabel
{
    Q_OBJECT

public:

    /*!
     *  The constructor.
     *
     *      @param [in] tagName     Name of the tag.
     *      @param [in] parent      The parent widget.
     *      @param [in] labelColor  Color of the tag.
     */
    TagLabel(QString const& tagName, QWidget* parent = 0, QString const& labelColor = QLatin1String("#DAE1DF"));

    /*!
     *  The destructor.
     */
    virtual ~TagLabel() = default;

    /*!
     * Paint the chip with a local stylesheet so AwmTheme QWidget background does not hide the tag color.
     * Added: 28.08.2026
     *
     * Palette Window is kept in sync so TagContainer::getTags() still reads the stored color.
     *
     * @param [in] tagColor Background color of the chip.
     */
    void ApplyChipColor(QColor const& tagColor);

protected:

    /*!
     *  Event handling for mouse release.
     *
     *      @param [in] ev  The mouse event.
     */
    virtual void mouseReleaseEvent(QMouseEvent *ev) final;

private:
    // Disable copying.
    TagLabel(TagLabel const& rhs);
    TagLabel& operator=(TagLabel const& rhs);

signals:

    /*!
     *  Signal for informing tag label click.
     *
     *      @param [in] labelItem   This label.
     */
    void clicked(TagLabel* labelItem);
};

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

