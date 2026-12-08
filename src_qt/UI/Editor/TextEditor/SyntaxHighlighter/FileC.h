#pragma once

#include "Base.h"

#include <UI/BuildOptions.h>

namespace SyntaxHighlighter
{

    class FileC : public Base
{
    Q_OBJECT

public:
    explicit FileC(QTextDocument* parent);

private:
    static QList<QStringList> getSyntaxList();
};

} // namespace SyntaxHighlighter
