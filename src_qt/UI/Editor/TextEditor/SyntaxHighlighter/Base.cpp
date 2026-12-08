#include <UI/BuildOptions.h>
#include "Base.h"

namespace SyntaxHighlighter
{
    static const int StateNormal = 0;

    Base::Base(QTextDocument* parent)
        : QSyntaxHighlighter(parent)
    {
        _defaultFormat.setForeground(QColor("#FFFFFF"));
    }

    void Base::buildRules(const QList<QStringList>& syntaxInfos)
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
            if (!color.isValid())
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

    QRegularExpression Base::makeKeywordPattern(const QString& keyword) const
    {
        if (keyword.isEmpty())
            return QRegularExpression();
        QString escaped = QRegularExpression::escape(keyword);
        return QRegularExpression("\\b" + escaped + "\\b");
    }

    void Base::applyKeywordRules(const QString& text)
    {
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
    }

    void Base::applyAreaRulesInBlock(const QString& text)
    {
        const int blockState = previousBlockState();
        int offset = 0;

        if (blockState > 0 && blockState <= _areaRules.size())
        {
            const int ruleIndex = blockState - 1;
            const AreaRule& ar = _areaRules[ruleIndex];
            int endIdx = text.indexOf(ar.end);
            if (endIdx >= 0)
            {
                int formatLen = endIdx + ar.end.length();
                QTextCharFormat fmt;
                fmt.setForeground(ar.color);
                setFormat(0, formatLen, fmt);
                offset = formatLen;
            }
            else
            {
                QTextCharFormat fmt;
                fmt.setForeground(ar.color);
                setFormat(0, text.length(), fmt);
                setCurrentBlockState(blockState);
                return;
            }
        }

        while (offset < text.length())
        {
            int bestStart = -1;
            int bestLen = 0;
            int bestRuleIndex = -1;
            QTextCharFormat bestFormat;

            for (int i = 0; i < _areaRules.size(); ++i)
            {
                const AreaRule& ar = _areaRules[i];
                QRegularExpressionMatch m = ar.startPattern.match(text, offset);
                if (!m.hasMatch())
                    continue;
                int startIdx = m.capturedStart(0);
                int startLen = m.capturedLength(0);
                int searchFrom = startIdx + startLen;

                if (ar.end == "\n")
                {
                    int len = text.length() - startIdx;
                    if (bestStart < 0 || startIdx < bestStart)
                    {
                        bestStart = startIdx;
                        bestLen = len;
                        bestRuleIndex = i;
                        bestFormat.setForeground(ar.color);
                    }
                    continue;
                }

                int endIdx = text.indexOf(ar.end, searchFrom);
                int len;
                int newState = StateNormal;
                if (endIdx >= 0)
                    len = endIdx - startIdx + ar.end.length();
                else
                {
                    len = text.length() - startIdx;
                    newState = i + 1;
                }

                bool take = false;
                if (bestStart < 0)
                    take = true;
                else if (startIdx < bestStart)
                    take = true;
                else if (startIdx == bestStart && endIdx >= 0 && len < bestLen)
                    take = true;

                if (take)
                {
                    bestStart = startIdx;
                    bestLen = len;
                    bestRuleIndex = i;
                    bestFormat.setForeground(ar.color);
                    if (newState != StateNormal)
                    {
                        setFormat(bestStart, bestLen, bestFormat);
                        setCurrentBlockState(newState);
                        return;
                    }
                }
            }

            if (bestStart < 0)
                break;

            setFormat(bestStart, bestLen, bestFormat);
            offset = bestStart + bestLen;
        }

        setCurrentBlockState(StateNormal);
    }

    void Base::highlightBlock(const QString& text)
    {
        setFormat(0, text.length(), _defaultFormat);
        applyKeywordRules(text);
        applyAreaRulesInBlock(text);
    }

} // namespace SyntaxHighlighter
