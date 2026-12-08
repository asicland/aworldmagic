//-----------------------------------------------------------------------------
// File: ToolTipHintWidget.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 1.2.2011
//
// Description:
// Tool tip hint widget.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! ToolTipHintWidget class.
    //-----------------------------------------------------------------------------
    class ToolTipHintWidget : public QLabel
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         */
        ToolTipHintWidget();

        /*!
         *  Destructor.
         */
        ~ToolTipHintWidget();
    };

}; // end of 'namespace AL_UI'

