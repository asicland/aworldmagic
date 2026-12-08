#pragma once

#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Editor/TextEditor/TextEditorManager.h>
#include <UI/Editor/TextEditor/SyntaxHighlighter/Base.h>

namespace AL_UI
{

    class TextEditorFindOverlay;

    class AL_UI_EXPORT TextEditorSyntaxHighlighter : public TabDocument
    {
        Q_OBJECT

    public:
        TextEditorSyntaxHighlighter(QWidget *parent);

        ~TextEditorSyntaxHighlighter();

        virtual VLNV getIdentifyingVLNV() const;
        QString getDocumentName() const override;
        virtual void refresh();

        void loadFile(QString filePath, int lineNo, int columnNo);
        void saveFile(QString filePath);
        void loadFileLine();

        EFileType GetFileType();

        virtual void gotoLineTextDocument(int lineNum);

    private:
        TextEditorSyntaxHighlighter(const TextEditorSyntaxHighlighter& other);
        TextEditorSyntaxHighlighter& operator=(const TextEditorSyntaxHighlighter& other);

        // Changed: 10.11.2026 — Replaces the inline Ctrl+F widget tree (_overBox and search/replace children).
        //! Ctrl+F search and replace overlay. Qt parent is editorText. Added: 10.11.2026
        TextEditorFindOverlay* _FindOverlay;

        QString fileExtension;
        QString fullFilePath_;
        QTextEdit *editorLine;
        QTextEdit *editorText;
        QScopedPointer<QSyntaxHighlighter> _highlighter;
        int _lastLineCount;
        EFileType _FileType;

        void setupLayout();

    protected:
        void resizeEvent(QResizeEvent* event) override;
        void keyPressEvent(QKeyEvent* event) override;

    signals:

    public slots:
        virtual bool save();
        virtual bool saveAs();
        virtual void setProtection(bool locked);
    };

}; // end of 'namespace AL_UI'


