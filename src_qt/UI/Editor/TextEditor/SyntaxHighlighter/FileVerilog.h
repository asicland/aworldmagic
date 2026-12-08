#pragma once

#include "Base.h"


#include <UI/BuildOptions.h>

namespace SyntaxHighlighter
{

    class FileVerilog : public Base
{
    Q_OBJECT

public:
    explicit FileVerilog(QTextDocument* parent);

protected:
    QRegularExpression makeKeywordPattern(const QString& keyword) const override;

private:
    static QList<QStringList> getSyntaxList();
};

} // namespace SyntaxHighlighter
