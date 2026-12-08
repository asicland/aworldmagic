//-----------------------------------------------------------------------------
// File: HelpSearchWidget.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 8.8.2012
//
// Description:
// Help search widget.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! Help search widget.
    //-----------------------------------------------------------------------------
    class HelpSearchWidget : public QWidget
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         */
        HelpSearchWidget(QHelpSearchEngine* searchEngine, QWidget* parent = 0);

        /*!
         *  Destructor.
         */
        ~HelpSearchWidget();

    private slots:
        void onSearch();

    private:
        // Disable copying.
        HelpSearchWidget(HelpSearchWidget const& rhs);
        HelpSearchWidget& operator=(HelpSearchWidget const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The help search engine.
        QHelpSearchEngine* searchEngine_;
    };

    //-----------------------------------------------------------------------------

}


