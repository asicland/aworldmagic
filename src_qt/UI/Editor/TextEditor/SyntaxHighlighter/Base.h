#pragma once









#include <UI/BuildOptions.h>

namespace SyntaxHighlighter
{

    struct KeywordRule
    {
        QString keyword;
        QColor color;
        QRegularExpression pattern;
    };

    struct AreaRule
    {
        QString start;
        QString end;
        QColor color;
        QRegularExpression startPattern;
        QRegularExpression endPattern;
    };

    class Base : public QSyntaxHighlighter
    {
        Q_OBJECT

    public:
        explicit Base(QTextDocument* parent);
        ~Base() override = default;

    protected:
        void buildRules(const QList<QStringList>& syntaxInfos);
        virtual QRegularExpression makeKeywordPattern(const QString& keyword) const;
        void applyKeywordRules(const QString& text);
        void applyAreaRulesInBlock(const QString& text);
        void highlightBlock(const QString& text) override;

        QVector<KeywordRule> _keywordRules;
        QVector<AreaRule> _areaRules;
        QTextCharFormat _defaultFormat;
    };

} // namespace SyntaxHighlighter
