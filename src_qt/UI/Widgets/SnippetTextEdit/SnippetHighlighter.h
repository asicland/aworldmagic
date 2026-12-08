//-----------------------------------------------------------------------------
// File: SnippetHighlighter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 22.08.2012
//
// Description:
// Highlighter for snippet magic words.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Highlighter for snippet magic words.
    //-----------------------------------------------------------------------------
    class SnippetHighlighter : public QSyntaxHighlighter
    {
    public:
        /*!
         *  Constructor.
         */
        explicit SnippetHighlighter(QTextDocument* parent);

        /*!
         *  Destructor.
         */
        virtual ~SnippetHighlighter();

        /*!
         *  Adds magic words.
         *
         *      @param [in] magicWords The magic words to add.
         */
        void addMagicWords(QStringList const& magicWords);

        /*!
         *  Clears the magic words.
         */
        void clearMagicWords();

    protected:
        /*!
         *  Highlights a block of text.
         */
        void highlightBlock(QString const& text);

    private:
        // Disable copying.
        SnippetHighlighter(SnippetHighlighter const& rhs);
        SnippetHighlighter& operator=(SnippetHighlighter const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Magic words to highlight.
        QStringList magicWords_;
    };

}; // end of 'namespace AL_UI'

