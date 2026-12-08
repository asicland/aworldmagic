#pragma once






#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Editor/TextEditor/TextEditorManager.h>
#include <UI/Editor/TextEditor/VerilogSyntaxHighlighter.h>

namespace AL_UI
{

    class AL_UI_EXPORT TextEditorV : public TabDocument
    {
        Q_OBJECT

    public:
        TextEditorV(QWidget *parent);

        ~TextEditorV();

        virtual VLNV getIdentifyingVLNV() const;
        QString getDocumentName() const override;
        virtual void refresh();

        void loadFile(QString filePath, int lineNo, int columnNo);
        void saveFile(QString filePath);
        void loadFileLine();

    private:
        TextEditorV(const TextEditorV& other);
        TextEditorV& operator=(const TextEditorV& other);

        QString fileExtension;
        QString fullFilePath_;
        QTextEdit *editorLine;
        QTextEdit *editorText;
        QScopedPointer<VerilogSyntaxHighlighter> _highlighter;
        int _lastLineCount;

        void setupLayout();

    signals:

    public slots:
        virtual bool save();
        virtual bool saveAs();
        virtual void setProtection(bool locked);
    };

}; // end of 'namespace AL_UI'


