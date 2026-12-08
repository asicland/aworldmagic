#pragma once

#include "Base.h"

#include <UI/BuildOptions.h>

namespace SyntaxHighlighter
{

    class FileXml : public Base
    {
        Q_OBJECT

    public:
        explicit FileXml(QTextDocument* parent);

    private:
        static QList<QStringList> getSyntaxList();
    };

} // namespace SyntaxHighlighter
