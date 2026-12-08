#include <UI/BuildOptions.h>
#include "FileXml.h"

namespace SyntaxHighlighter
{

QList<QStringList> FileXml::getSyntaxList()
{
    static const QList<QStringList> syntax_xml = {
        {"<", ">", "#59A5F9"},
        {"<", "/>", "#59A5F9"},
        {"</", ">", "#59A5F9"},
        {"\"", "\"", "#F0A962"}
    };
    return syntax_xml;
}

FileXml::FileXml(QTextDocument* parent)
    : Base(parent)
{
    buildRules(getSyntaxList());
}

} // namespace SyntaxHighlighter
