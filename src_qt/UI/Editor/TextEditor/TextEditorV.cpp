#include <UI/BuildOptions.h>
#include "TextEditorV.h"

















#include <UI/Editor/TextEditor/TextEditorManager.h>
#include <UI/Editor/TextEditor/VerilogSyntaxHighlighter.h>


namespace AL_UI
{

    TextEditorV::TextEditorV(QWidget *parent) : TabDocument(parent, DOC_PROTECTION_SUPPORT)
    {
        supportedWindows_ |= TabDocument::TEXTEDITORWINDOW;

        // Changed: 05.10.2026 — The opener sets the text-editor kind from the file path.

        // Setup UI
        QHBoxLayout *hBoxLayout = new QHBoxLayout(this);
        hBoxLayout->SetMaximumSize;
        hBoxLayout->setSpacing(1);

        editorLine = new QTextEdit(this);
        editorLine->setFixedWidth(50);
        QSizePolicy editorLinePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Expanding);
        editorLine->setSizePolicy(editorLinePolicy);
        editorLine->setReadOnly(true);
        editorLine->setTextInteractionFlags(Qt::NoTextInteraction);
        editorLine->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        editorLine->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        editorLine->setStyleSheet("background-color: black; color: white;");
        editorLine->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

        editorText = new QTextEdit(this);
        QSizePolicy editorTextPolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        editorText->setSizePolicy(editorTextPolicy);
        editorText->setStyleSheet("background-color: black; color: white;");
        editorText->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

        hBoxLayout->addWidget(editorLine);
        hBoxLayout->addWidget(editorText);

        setLayout(hBoxLayout);

        connect(editorLine->verticalScrollBar(), &QScrollBar::valueChanged, editorText->verticalScrollBar(), &QScrollBar::setValue);
        connect(editorText->verticalScrollBar(), &QScrollBar::valueChanged, editorLine->verticalScrollBar(), &QScrollBar::setValue);
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorV::loadFileLine);
        // Changed: 14.10.2026 — textChanged stays on QTextEdit. The receiver is TabDocument::signalContentChanged.
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorV::signalContentChanged);

        fileExtension.clear();
        fullFilePath_.clear();
        _lastLineCount = 0;

        _highlighter.reset(new VerilogSyntaxHighlighter(editorText->document(),
            TextEditorManager::getInstance().syntaxChecker("v")));
    }



    TextEditorV::~TextEditorV()
    {

    }



    void TextEditorV::setProtection( bool locked )
    {
        TabDocument::setProtection(locked);
    }



    VLNV TextEditorV::getIdentifyingVLNV() const
    {
        return getDocumentVLNV();
    }



    QString TextEditorV::getDocumentName() const
    {
        return fullFilePath_.isEmpty() ? TabDocument::getDocumentName() : fullFilePath_;
    }



    void TextEditorV::refresh()
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        bool locked = isProtected();

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        TabDocument::refresh();

        setProtection(locked);

        QApplication::restoreOverrideCursor();
    }



    bool TextEditorV::save()
    {
        QString filePath = getDocumentName();
        saveFile(filePath);

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        return false;
    }



    bool TextEditorV::saveAs()
    {
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        return true;
    }



    void TextEditorV::loadFile(QString filePath, int lineNo, int columnNo)
    {
        QFile file(filePath);
        file.open(QFile::ReadOnly | QFile::Text);

        QTextStream fileText(&file);

        QString fileTexts = fileText.readAll();

        if (fileTexts.endsWith("\n"))
        {
            fileTexts.chop(1);
        }
        file.close();

        editorText->setText(fileTexts);
        loadFileLine();
        _highlighter->rehighlight();
        QFileInfo fileInfo(file);
        fileExtension = fileInfo.suffix();

        fullFilePath_ = filePath;
        setObjectName(QString(filePath));
        setDocumentName(QFileInfo(filePath).fileName());
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);
    }



    void TextEditorV::saveFile(QString filePath)
    {
        QFile file(filePath);
        file.open(QFile::WriteOnly | QFile::Text);

        QTextStream fileOut(&file);

        QString fileTexts = editorText->toPlainText();
        fileOut << fileTexts;

        file.close();
    }

    void TextEditorV::loadFileLine()
    {
        int lineNumber = editorText->document()->blockCount();
        if (lineNumber == _lastLineCount)
            return;
        _lastLineCount = lineNumber;

        QString lines;
        lines.reserve(lineNumber * 4);
        for (int i = 1; i <= lineNumber; i++)
        {
            if (i > 1)
                lines += "\n";
            lines += QString::number(i);
        }
        editorLine->setText(lines);
    }


}; // end of 'namespace AL_UI'