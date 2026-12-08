#pragma once





#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Editor/TextEditor/TextEditorManager.h>

namespace AL_UI
{

    class AL_UI_EXPORT TextEditorC : public TabDocument
    {
        Q_OBJECT

    public:
        TextEditorC(QWidget *parent);

        ~TextEditorC();

        virtual VLNV getIdentifyingVLNV() const;
        QString getDocumentName() const override;
        virtual void refresh();

        void loadFile(QString filePath, int lineNo, int columnNo);
        void saveFile(QString filePath);
        void loadFileLine();

    private:
        TextEditorC(const TextEditorC& other);
        TextEditorC& operator=(const TextEditorC& other);

        QString fileExtension;
        QString fullFilePath_;
        QTextEdit *editorLine;
        QTextEdit *editorText;

        void setupLayout();
        void syntaxHighlighter();
        void areaHighlighter();

    signals:

    public slots:
        virtual bool save();
        virtual bool saveAs();
        virtual void setProtection(bool locked);
    };

}; // end of 'namespace AL_UI'


