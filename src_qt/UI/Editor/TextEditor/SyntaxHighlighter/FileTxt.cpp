#include <UI/BuildOptions.h>
#include "FileTxt.h"

namespace SyntaxHighlighter
{
    QList<QStringList> FileTxt::getSyntaxList()
    {
        QList<QStringList> syntax_txt = {
                {"", "", "#ffffff"}
        };

        return syntax_txt;
    }

    FileTxt::FileTxt(QTextDocument* parent)
        : Base(parent)
    {
        buildRules(getSyntaxList());
    }

    void FileTxt::highlightBlock(const QString& text)
    {

    }

} // namespace SyntaxHighlighter
