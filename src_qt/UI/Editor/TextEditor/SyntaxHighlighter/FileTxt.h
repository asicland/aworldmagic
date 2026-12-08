#pragma once

#include "Base.h"

#include <UI/BuildOptions.h>

namespace SyntaxHighlighter
{

    class FileTxt : public Base
    {
        Q_OBJECT

    public:
        explicit FileTxt(QTextDocument* parent);
        void highlightBlock(const QString& text) override;

    private:
        static QList<QStringList> getSyntaxList();
    };

} // namespace SyntaxHighlighter
