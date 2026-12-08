#include <UI/BuildOptions.h>
#include "TextEditorC.h"

















#include <UI/Editor/TextEditor/TextEditorManager.h>


namespace AL_UI
{

    TextEditorC::TextEditorC(QWidget *parent) : TabDocument(parent, DOC_PROTECTION_SUPPORT)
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
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorC::loadFileLine);
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorC::syntaxHighlighter);
        // Changed: 14.10.2026 — textChanged stays on QTextEdit. The receiver is TabDocument::signalContentChanged.
        connect(editorText, &QTextEdit::textChanged, this, &TextEditorC::signalContentChanged);

        fileExtension.clear();
        fullFilePath_.clear();
    }



    TextEditorC::~TextEditorC()
    {

    }



    void TextEditorC::setProtection( bool locked )
    {
        TabDocument::setProtection(locked);
    }



    VLNV TextEditorC::getIdentifyingVLNV() const
    {
        return getDocumentVLNV();
    }



    QString TextEditorC::getDocumentName() const
    {
        return fullFilePath_.isEmpty() ? TabDocument::getDocumentName() : fullFilePath_;
    }



    void TextEditorC::refresh()
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        bool locked = isProtected();

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        TabDocument::refresh();

        setProtection(locked);

        QApplication::restoreOverrideCursor();
    }



    bool TextEditorC::save()
    {
        QString filePath = getDocumentName();
        saveFile(filePath);

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        return false;
    }



    bool TextEditorC::saveAs()
    {
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        return true;
    }



    void TextEditorC::loadFile(QString filePath, int lineNo, int columnNo)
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

        /*editorText->moveCursor(QTextCursor::Start);
        for (int i = 0; i < lineNo; i++) {
            editorText->moveCursor(QTextCursor::Down);
        }
        editorText->setFocus();*/

        QFileInfo fileInfo(file);
        fileExtension = fileInfo.suffix();

        syntaxHighlighter();

        fullFilePath_ = filePath;
        setObjectName(QString(filePath));
        setDocumentName(QFileInfo(filePath).fileName());
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);
    }



    void TextEditorC::saveFile(QString filePath)
    {
        QFile file(filePath);
        file.open(QFile::WriteOnly | QFile::Text);

        QTextStream fileOut(&file);

        QString fileTexts = editorText->toPlainText();
        fileOut << fileTexts;

        file.close();
    }



    void TextEditorC::loadFileLine()
    {
        QString lines = "";

        int lineNumber = editorText->document()->blockCount();

        for (int i = 1; i < lineNumber + 1; i++)
        {
            if (i == 1)
            {
                lines += QString::number(i);
            }

            else
            {
                lines += "\n" + QString::number(i);
            }
        }

        editorLine->setText(lines);
    }



    void TextEditorC::syntaxHighlighter()
    {
        editorText->blockSignals(true);

        QTextCursor textCursor = editorText->textCursor();
        QTextCharFormat textFormat;
        QList<QStringList> syntaxInfos = TextEditorManager::getInstance().syntaxChecker(fileExtension);
        QTextDocument *textDocu = editorText->document();

        textCursor.select(QTextCursor::Document);

        textFormat.setForeground(QColor("#FFFFFF"));
        textCursor.setCharFormat(textFormat);

        textCursor = editorText->textCursor();

        textCursor.movePosition(QTextCursor::Start);

        for (int syntaxNum = 0; syntaxNum < syntaxInfos.length(); syntaxNum++)
        {
            while (!(textCursor = textDocu->find(QString(syntaxInfos[syntaxNum][0]), textCursor)).isNull())
            {
                int cursorStart = textCursor.selectionStart();
                int cursorEnd = textCursor.selectionEnd();

                QChar textBefore = (cursorStart > 0) ? textDocu->characterAt(cursorStart - 1) : QChar();
                QChar textAfter = (cursorEnd < textDocu->characterCount()) ? textDocu->characterAt(cursorEnd) : QChar();

                bool isBoundaryBefore = textBefore.isNull() || textBefore.isSpace() || textBefore.isPunct();
                bool isBoundaryAfter = textAfter.isNull() || textAfter.isSpace() || textAfter.isPunct();

    #ifdef  _WIN32
                if (textBefore == QChar('_') || textAfter == QChar('_'))
    #else
                if (textBefore == "_" || textAfter == "_")
    #endif
                {
                    isBoundaryBefore = false;
                    isBoundaryAfter = false;
                }

                if (textCursor.selectedText() == QString(syntaxInfos[syntaxNum][0]) && isBoundaryBefore && isBoundaryAfter)
                {
                    if (QString(syntaxInfos[syntaxNum][1]) == "")
                    {
                            textFormat.setForeground(QColor(QString(syntaxInfos[syntaxNum][2])));
                            textCursor.setCharFormat(textFormat);
                    }
                }
            }
        }

        areaHighlighter();

        editorText->blockSignals(false);
    }



    void TextEditorC::areaHighlighter()
    {
        QString fileTexts = editorText->toPlainText();
        QTextCursor textCursor = editorText->textCursor();
        QTextCharFormat textFormat;

        QList<QStringList> syntaxInfos = TextEditorManager::getInstance().syntaxChecker(fileExtension);

        QRegularExpressionMatchIterator regExpMatchIter;
        QRegularExpressionMatch regExpMatch;

        textCursor.movePosition(QTextCursor::Start);

        for (int syntaxNum = 0; syntaxNum < syntaxInfos.length(); syntaxNum++)
        {
            QString syntax_0 = syntaxInfos[syntaxNum][0];
            QString syntax_1 = syntaxInfos[syntaxNum][1];
            QString syntax_2 = syntaxInfos[syntaxNum][2];

            if (syntax_1 != "")
            {
                if (syntax_1 == "\n")
                {
                    QRegularExpression regExp(syntax_0 + ".*");
                    regExpMatchIter = regExp.globalMatch(fileTexts);
                }

                else
                {
                    QRegularExpression regExp(syntax_0 + ".*?" + syntax_1);
                    regExpMatchIter = regExp.globalMatch(fileTexts);
                }

                while (regExpMatchIter.hasNext())
                {
                    regExpMatch = regExpMatchIter.next();

                    if (regExpMatch.hasMatch())
                    {
                        int startMatch = regExpMatch.capturedStart(0);
                        int lengthMatch = regExpMatch.capturedLength(0);

                        textCursor.setPosition(startMatch);
                        textCursor.movePosition(QTextCursor::NextCharacter, QTextCursor::KeepAnchor, lengthMatch);

                        textFormat.setForeground(QColor(syntax_2));
                        textCursor.setCharFormat(textFormat);
                    }
                }
            }
        }
    }

}; // end of 'namespace AL_UI'