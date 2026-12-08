#include <UI/BuildOptions.h>

#include <UI/Editor/TextEditor/TextEditorFindOverlay.h>
#include <UI/Editor/TextEditor/TextEditorGotoLineDialog.h>
#include <UI/Editor/TextEditor/TextEditorManager.h>
#include <UI/Editor/TextEditor/SyntaxHighlighter/Base.h>
#include <UI/Editor/TextEditor/SyntaxHighlighter/FileC.h>
#include <UI/Editor/TextEditor/SyntaxHighlighter/FileVerilog.h>
#include <UI/Editor/TextEditor/SyntaxHighlighter/FileXml.h>
#include <UI/Editor/TextEditor/SyntaxHighlighter/FileTxt.h>

#include "TextEditorSyntaxHighlighter.h"

namespace AL_UI
{
    TextEditorSyntaxHighlighter::TextEditorSyntaxHighlighter(QWidget* parent)
        : TabDocument(parent, DOC_PROTECTION_SUPPORT)
        , _FindOverlay(nullptr)
    {
        supportedWindows_ |= TabDocument::TEXTEDITORWINDOW;

        // Changed: 05.10.2026 — The opener sets the text-editor kind from the file path.

        // NOTE : Setup Text Editor
        QHBoxLayout* hBoxLayout = new QHBoxLayout(this);
        hBoxLayout->SetMaximumSize;
        hBoxLayout->setSpacing(1);

        QSizePolicy editorLinePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Expanding);

        editorLine = new QTextEdit(this);
        editorLine->setFixedWidth(50);
        editorLine->setSizePolicy(editorLinePolicy);
        editorLine->setReadOnly(true);
        editorLine->setTextInteractionFlags(Qt::NoTextInteraction);
        editorLine->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        editorLine->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        editorLine->setStyleSheet("background-color: black; color: white;");
        editorLine->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

        QSizePolicy editorTextPolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        editorText = new QTextEdit(this);
        editorText->setSizePolicy(editorTextPolicy);
        editorText->setStyleSheet("background-color: black; color: white;");
        editorText->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

        setFocusPolicy(Qt::StrongFocus);
        setFocusProxy(editorText);

        hBoxLayout->addWidget(editorLine);
        hBoxLayout->addWidget(editorText);

        setLayout(hBoxLayout);

        // Changed: 10.11.2026 — Ctrl+F widgets, highlights, and replace live on TextEditorFindOverlay.
        _FindOverlay = new TextEditorFindOverlay(editorText);

        // NOTE : Setup Signal
        connect(editorLine->verticalScrollBar(), &QScrollBar::valueChanged, editorText->verticalScrollBar(), &QScrollBar::setValue);
        connect(editorText->verticalScrollBar(), &QScrollBar::valueChanged, editorLine->verticalScrollBar(), &QScrollBar::setValue);
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorSyntaxHighlighter::loadFileLine);
        // Changed: 14.10.2026 — textChanged stays on QTextEdit. The receiver is TabDocument::signalContentChanged.
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorSyntaxHighlighter::signalContentChanged);

        // NOTE : Initialize
        fileExtension.clear();
        fullFilePath_.clear();
        _lastLineCount = 0;

        _FileType = EFileType::Text;

        //_highlighter.reset(new SyntaxHighlighter::FileTxt(editorText->document()));
    }



    TextEditorSyntaxHighlighter::~TextEditorSyntaxHighlighter()
    {

    }



    EFileType TextEditorSyntaxHighlighter::GetFileType()
    {
        return _FileType;
    }



    void TextEditorSyntaxHighlighter::gotoLineTextDocument(int lineNum)
    {
        QTextBlock docBlock = editorText->document()->findBlockByNumber(lineNum - 1);

        if (!docBlock.isValid())
        {
            return;
        }

        QTextCursor cursor(docBlock);

        int cursorPos = docBlock.position();

        cursor.setPosition(cursorPos);

        setFocus();

        editorText->setTextCursor(cursor);
    }



    void TextEditorSyntaxHighlighter::setProtection( bool locked )
    {
        TabDocument::setProtection(locked);
    }



    VLNV TextEditorSyntaxHighlighter::getIdentifyingVLNV() const
    {
        return getDocumentVLNV();
    }



    QString TextEditorSyntaxHighlighter::getDocumentName() const
    {
        return fullFilePath_.isEmpty() ? TabDocument::getDocumentName() : fullFilePath_;
    }



    void TextEditorSyntaxHighlighter::refresh()
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        bool locked = isProtected();

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        TabDocument::refresh();

        setProtection(locked);

        QApplication::restoreOverrideCursor();
    }



    bool TextEditorSyntaxHighlighter::save()
    {
        QString filePath = getDocumentName();
        saveFile(filePath);

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        return false;
    }



    bool TextEditorSyntaxHighlighter::saveAs()
    {
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        return true;
    }



    void TextEditorSyntaxHighlighter::loadFile(QString filePath, int lineNo, int columnNo)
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

        QFileInfo fileInfo(file);
        fileExtension = fileInfo.suffix();

        if (fileExtension == "v" || fileExtension == "vh" || fileExtension == "sv")
        {
            _highlighter.reset(new SyntaxHighlighter::FileVerilog(editorText->document()));
            _FileType = EFileType::Verilog_Source;
        }
        else if (fileExtension == "c" || fileExtension == "h")
        {
            _highlighter.reset(new SyntaxHighlighter::FileC(editorText->document()));
            _FileType = EFileType::C_Source;
        }
        else if (fileExtension == "xml")
        {
            _highlighter.reset(new SyntaxHighlighter::FileXml(editorText->document()));
            _FileType = EFileType::IPXact_Xml;
        }
        else
        {
            _highlighter.reset(new SyntaxHighlighter::FileTxt(editorText->document()));
            _FileType = EFileType::Text;
        }

        _highlighter->rehighlight();

        fullFilePath_ = filePath;

        setObjectName(QString(filePath));
        setDocumentName(QFileInfo(filePath).fileName());
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);
    }



    void TextEditorSyntaxHighlighter::saveFile(QString filePath)
    {
        QFile file(filePath);
        file.open(QFile::WriteOnly | QFile::Text);

        QTextStream fileOut(&file);

        QString fileTexts = editorText->toPlainText();
        fileOut << fileTexts;

        file.close();
    }



    void TextEditorSyntaxHighlighter::loadFileLine()
    {
        int lineNumber = editorText->document()->blockCount();
        
        if (lineNumber == _lastLineCount)
        {
            return;
        }

        _lastLineCount = lineNumber;

        QString lines;
        lines.reserve(lineNumber * 4);

        for (int i = 1; i <= lineNumber; i++)
        {
            if (i > 1)
            {
                lines += "\n";
            }

            lines += QString::number(i);
        }

        editorLine->setText(lines);
    }



    void TextEditorSyntaxHighlighter::resizeEvent(QResizeEvent* e)
    {
        QWidget::resizeEvent(e);

        // Changed: 10.11.2026 — Position the find overlay through TextEditorFindOverlay::RecalcLayout.
        _FindOverlay->RecalcLayout();
    }



    void TextEditorSyntaxHighlighter::keyPressEvent(QKeyEvent* event)
    {
        if (event->modifiers() & Qt::ControlModifier && event->key() == Qt::Key_F)
        {
            // Changed: 10.11.2026 — Show the find overlay owned by TextEditorFindOverlay.
            _FindOverlay->ShowFind();

            return;
        }

        // Changed: 06.11.2026 — Ctrl+G opens Go to Line. A valid line moves the
        // cursor via gotoLineTextDocument; Cancel leaves the cursor unchanged.
        if (event->modifiers() == Qt::ControlModifier && event->key() == Qt::Key_G)
        {
            event->accept();

            // Document line count (block count, at least 1). Added: 06.11.2026
            int const maxLine = editorText->document()->blockCount();
            // 1-based line under the caret, prefilled in the dialog. Added: 06.11.2026
            int const currentLine = editorText->textCursor().blockNumber() + 1;
            // Line accepted by the dialog. Added: 06.11.2026
            int lineNum = 0;
            if (TextEditorGotoLineDialog::Exec(window(), currentLine, maxLine, &lineNum))
            {
                gotoLineTextDocument(lineNum);
            }

            return;
        }

        if (event->key() == Qt::Key_Escape)
        {
            // Changed: 10.11.2026 — Hide the find overlay and clear its highlights.
            _FindOverlay->HideFind();

            return;
        }

        QWidget::keyPressEvent(event);
    }
}; // end of 'namespace AL_UI'