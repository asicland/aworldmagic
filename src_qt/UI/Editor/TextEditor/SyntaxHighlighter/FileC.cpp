#include <UI/BuildOptions.h>
#include "FileC.h"

namespace SyntaxHighlighter
{

QList<QStringList> FileC::getSyntaxList()
{
    static const QList<QStringList> syntax_c = {
        {"\'", "\'", "#F0A962"},
        {"\"", "\"", "#F0A962"},
        {"//", "\n", "#006400"},
        {"/*", "*/", "#006400"},
        {"auto", "", "#0069D1"},
        {"break", "", "#EC5EB9"},
        {"case", "", "#59A5F9"},
        {"char", "", "#0069D1"},
        {"const", "", "#0069D1"},
        {"continue", "", "#0069D1"},
        {"default", "", "#0069D1"},
        {"do", "", "#0069D1"},
        {"double", "", "#0069D1"},
        {"else", "", "#0069D1"},
        {"enum", "", "#0069D1"},
        {"extern", "", "#0069D1"},
        {"float", "", "#0069D1"},
        {"for", "", "#59A5F9"},
        {"goto", "", "#0069D1"},
        {"if", "", "#0069D1"},
        {"include", "", "#EC5EB9"},
        {"int", "", "#0069D1"},
        {"long", "", "#0069D1"},
        {"register", "", "#0069D1"},
        {"return", "", "#EC5EB9"},
        {"short", "", "#0069D1"},
        {"signed", "", "#0069D1"},
        {"sizeof", "", "#0069D1"},
        {"static", "", "#0069D1"},
        {"struct", "", "#0069D1"},
        {"switch", "", "#59A5F9"},
        {"typedef", "", "#0069D1"},
        {"union", "", "#0069D1"},
        {"unsigned", "", "#0069D1"},
        {"void", "", "#0069D1"},
        {"volatile", "", "#0069D1"},
        {"while", "", "#0069D1"}
    };
    return syntax_c;
}

FileC::FileC(QTextDocument* parent)
    : Base(parent)
{
    buildRules(getSyntaxList());
}

} // namespace SyntaxHighlighter
