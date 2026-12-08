#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VerilogHighlighter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 15.02.2017
//
// Description:
// Verilog language-specific highlight rules.
//-----------------------------------------------------------------------------



#include "VerilogSourceHighlight.h"

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: VerilogSourceHighlight::VerilogSourceHighlight()
//-----------------------------------------------------------------------------
VerilogSourceHighlight::VerilogSourceHighlight(): SourceHighlightStyle()
{

}

//-----------------------------------------------------------------------------
// Function: VerilogSourceHighlight::~VerilogSourceHighlight()
//-----------------------------------------------------------------------------
VerilogSourceHighlight::~VerilogSourceHighlight()
{

}

//-----------------------------------------------------------------------------
// Function: VerilogSourceHighlight::preprocessorDirectives()
//-----------------------------------------------------------------------------
QStringList VerilogSourceHighlight::preprocessorDirectives() const
{
    QStringList directives;
    directives << "`include" << "`ifndef" << "`ifdef"
        << "`if" << "`endif" << "`elsif" << "`else" << "`undef" << "`define";

    return directives;
}

//-----------------------------------------------------------------------------
// Function: VerilogSourceHighlight::keywords()
//-----------------------------------------------------------------------------
QStringList VerilogSourceHighlight::keywords() const
{
    QStringList keywordList;
    keywordList << "assign" << "and" << "always" << "begin" 
        << "case" << "deassign" << "default" 
        << "defparam" << "end" << "edge"
        << "else" << "endcase" << "endfunction"
        << "endgenerate" << "endmodule" << "for" 
        << "if" << "function" << "generate" 
        << "integer" << "inout" << "input"
        << "localparam" << "macromodule" << "module"
        << "negedge" << "output"  << "or" << "parameter"
        << "posedge" << "real" << "realtime"
        << "reg" << "signed" << "time"
        << "tri" << "tri0" << "tri1"
        << "triand" << "wand" << "trior"
        << "wor" << "trireg" << "while"
        << "wire";

    return keywordList;
}

//-----------------------------------------------------------------------------
// Function: VerilogSourceHighlight::applyLanguageSpecificRules()
//-----------------------------------------------------------------------------
void VerilogSourceHighlight::applyLanguageSpecificRules(LanguageHighlighter* highlighter) const
{
    AL_UI::HighlightStyleDesc stringStyle;
    stringStyle.color = KactusColors::STRING_HIGHLIGHT;

    highlighter->setStyle(LanguageHighlighter::STRING, stringStyle);

    AL_UI::HighlightStyleDesc preprocessorStyle;
    preprocessorStyle.color = KactusColors::PREPROCESSOR_HIGHLIGHT;

    highlighter->setStyle(LanguageHighlighter::PREPROCESSOR, preprocessorStyle);

    AL_UI::HighlightStyleDesc functionStyle;
    functionStyle.color = KactusColors::FUNCTION_HIGHLIGHT;

    highlighter->setStyle(LanguageHighlighter::LANGUAGE_SPECIFIC, functionStyle);

    QRegularExpression function("[$]\\w+");
    highlighter->addRule(function, LanguageHighlighter::LANGUAGE_SPECIFIC);
}

} // namespace AL_Plugins
