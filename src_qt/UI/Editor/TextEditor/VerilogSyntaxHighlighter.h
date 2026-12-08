#pragma once









#include <UI/BuildOptions.h>

namespace AL_UI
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

class AL_UI_EXPORT VerilogSyntaxHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    explicit VerilogSyntaxHighlighter(QTextDocument* parent, const QList<QStringList>& syntaxInfos);
    ~VerilogSyntaxHighlighter() override = default;

protected:
    void highlightBlock(const QString& text) override;

private:
    void buildRules(const QList<QStringList>& syntaxInfos);
    static QRegularExpression makeKeywordPattern(const QString& keyword);

    QVector<KeywordRule> _keywordRules;
    QVector<AreaRule> _areaRules;
    QTextCharFormat _defaultFormat;
};

} // namespace AL_UI
