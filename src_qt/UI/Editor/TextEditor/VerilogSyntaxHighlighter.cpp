#include <UI/BuildOptions.h>
#include "VerilogSyntaxHighlighter.h"





namespace AL_UI
{

enum BlockState
{
    StateNormal = 0,
    StateInBlockComment = 1,
    StateInString = 2
};

QRegularExpression VerilogSyntaxHighlighter::makeKeywordPattern(const QString& keyword)
{
    if (keyword.isEmpty())
        return QRegularExpression();
    if (keyword == QLatin1String("`"))
        return QRegularExpression("`(?!\\w)");
    QString escaped = QRegularExpression::escape(keyword);
    if (keyword.startsWith(QLatin1Char('`')))
        return QRegularExpression(escaped + "\\b");
    return QRegularExpression("\\b" + escaped + "\\b");
}

VerilogSyntaxHighlighter::VerilogSyntaxHighlighter(QTextDocument* parent, const QList<QStringList>& syntaxInfos)
    : QSyntaxHighlighter(parent)
{
    _defaultFormat.setForeground(QColor("#FFFFFF"));
    buildRules(syntaxInfos);
}

void VerilogSyntaxHighlighter::buildRules(const QList<QStringList>& syntaxInfos)
{
    _keywordRules.clear();
    _areaRules.clear();

    for (const QStringList& row : syntaxInfos)
    {
        if (row.size() < 3)
            continue;
        const QString& start = row[0];
        const QString& end = row[1];
        QColor color(row[2]);
        if (color.isValid() == false)
            color = QColor("#FFFFFF");

        if (end.isEmpty())
        {
            KeywordRule kr;
            kr.keyword = start;
            kr.color = color;
            kr.pattern = makeKeywordPattern(start);
            if (kr.pattern.isValid())
                _keywordRules.append(kr);
        }
        else
        {
            AreaRule ar;
            ar.start = start;
            ar.end = end;
            ar.color = color;
            ar.startPattern = QRegularExpression(QRegularExpression::escape(start));
            ar.endPattern = QRegularExpression(QRegularExpression::escape(end));
            _areaRules.append(ar);
        }
    }
}

void VerilogSyntaxHighlighter::highlightBlock(const QString& text)
{
    setFormat(0, text.length(), _defaultFormat);

    for (const KeywordRule& kr : _keywordRules)
    {
        QRegularExpressionMatchIterator it = kr.pattern.globalMatch(text);
        while (it.hasNext())
        {
            QRegularExpressionMatch m = it.next();
            QTextCharFormat fmt;
            fmt.setForeground(kr.color);
            setFormat(m.capturedStart(0), m.capturedLength(0), fmt);
        }
    }

    const int blockState = previousBlockState();
    int offset = 0;

    if (blockState == StateInBlockComment)
    {
        int endIdx = text.indexOf("*/");
        if (endIdx >= 0)
        {
            endIdx += 2;
            QTextCharFormat commentFormat;
            for (const AreaRule& ar : _areaRules)
            {
                if (ar.start == "/*" && ar.end == "*/")
                {
                    commentFormat.setForeground(ar.color);
                    break;
                }
            }
            setFormat(0, endIdx, commentFormat);
            offset = endIdx;
        }
        else
        {
            QTextCharFormat commentFormat;
            for (const AreaRule& ar : _areaRules)
            {
                if (ar.start == "/*" && ar.end == "*/")
                {
                    commentFormat.setForeground(ar.color);
                    break;
                }
            }
            setFormat(0, text.length(), commentFormat);
            setCurrentBlockState(StateInBlockComment);
            return;
        }
    }
    else if (blockState == StateInString)
    {
        QTextCharFormat stringFormat;
        for (const AreaRule& ar : _areaRules)
        {
            if (ar.start == "\"" && ar.end == "\"")
            {
                stringFormat.setForeground(ar.color);
                break;
            }
        }
        int endIdx = text.indexOf(QLatin1Char('"'));
        if (endIdx >= 0)
        {
            setFormat(0, endIdx + 1, stringFormat);
            offset = endIdx + 1;
        }
        else
        {
            setFormat(0, text.length(), stringFormat);
            setCurrentBlockState(StateInString);
            return;
        }
    }

    while (offset < text.length())
    {
        int nextComment = -1;
        int nextBlockComment = -1;
        int nextString = -1;
        int lenComment = 0;
        int lenBlockComment = 0;
        int lenString = 0;
        QTextCharFormat usedFormat;

        for (const AreaRule& ar : _areaRules)
        {
            if (ar.end == "\n")
            {
                QRegularExpressionMatch m = ar.startPattern.match(text, offset);
                if (m.hasMatch())
                {
                    int startIdx = m.capturedStart(0);
                    if (nextComment < 0 || startIdx < nextComment)
                    {
                        nextComment = startIdx;
                        lenComment = text.length() - startIdx;
                        usedFormat.setForeground(ar.color);
                    }
                }
            }
            else if (ar.start == "/*" && ar.end == "*/")
            {
                QRegularExpressionMatch m = ar.startPattern.match(text, offset);
                if (m.hasMatch())
                {
                    int startIdx = m.capturedStart(0);
                    int endIdx = text.indexOf("*/", startIdx + 2);
                    if (endIdx >= 0)
                    {
                        int len = endIdx - startIdx + 2;
                        if (nextBlockComment < 0 || startIdx < nextBlockComment)
                        {
                            nextBlockComment = startIdx;
                            lenBlockComment = len;
                            usedFormat.setForeground(ar.color);
                        }
                    }
                    else
                    {
                        if (nextBlockComment < 0 || startIdx < nextBlockComment)
                        {
                            nextBlockComment = startIdx;
                            lenBlockComment = text.length() - startIdx;
                            usedFormat.setForeground(ar.color);
                        }
                    }
                }
            }
            else if (ar.start == "\"" && ar.end == "\"")
            {
                int idx = text.indexOf(QLatin1Char('"'), offset);
                if (idx >= 0)
                {
                    int endIdx = text.indexOf(QLatin1Char('"'), idx + 1);
                    if (endIdx >= 0)
                    {
                        int len = endIdx - idx + 1;
                        if (nextString < 0 || idx < nextString)
                        {
                            nextString = idx;
                            lenString = len;
                            QTextCharFormat sf;
                            sf.setForeground(ar.color);
                            usedFormat = sf;
                        }
                    }
                    else
                    {
                        if (nextString < 0 || idx < nextString)
                        {
                            nextString = idx;
                            lenString = text.length() - idx;
                            QTextCharFormat sf;
                            sf.setForeground(ar.color);
                            usedFormat = sf;
                        }
                    }
                }
            }
        }

        int chosenStart = -1;
        int chosenLen = 0;
        int newState = StateNormal;

        if (nextComment >= 0 && (nextBlockComment < 0 || nextComment <= nextBlockComment) && (nextString < 0 || nextComment <= nextString))
        {
            chosenStart = nextComment;
            chosenLen = lenComment;
        }
        else if (nextBlockComment >= 0 && (nextString < 0 || nextBlockComment <= nextString))
        {
            chosenStart = nextBlockComment;
            chosenLen = lenBlockComment;
            if (chosenStart + chosenLen > text.length())
                newState = StateInBlockComment;
        }
        else if (nextString >= 0)
        {
            chosenStart = nextString;
            chosenLen = lenString;
            if (chosenStart + chosenLen > text.length())
                newState = StateInString;
        }

        if (chosenStart < 0)
            break;

        setFormat(chosenStart, chosenLen, usedFormat);
        offset = chosenStart + chosenLen;
        if (newState != StateNormal)
        {
            setCurrentBlockState(newState);
            return;
        }
    }

    setCurrentBlockState(StateNormal);
}

} // namespace AL_UI
