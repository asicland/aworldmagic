#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VerilogPortParser.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 24.09.2014
//
// Description:
// Parser for Verilog ports.
//-----------------------------------------------------------------------------












#include "VerilogPortParser.h"

#include "VerilogSyntax.h"

namespace AL_Plugins
{

    //! Verilog port directions.
    const QString PORT_DIRECTION("input|output|inout");

    //! Verilog port types (explicit keywords only — do not use \\w+ or port names are consumed as type).
    const QString PORT_TYPE(
        "(?:reg|logic|bit|byte|shortint|int|integer|longint|time|real|shortreal|realtime)");

    //! Optional leading comma before direction (ROA/Generator ANSI style).
    const QString LEADING_COMMA("(?:\\s*,\\s*)?");

    //! Subset of Verilog preprocessor commands.
    const QString PREPROCESSOR_COMMAND("`(?:ifdef|ifndef|endif)[^\\r\\n]*");

    //! Port declaration ends if preprocessor command is found. Preceding comment will be included.
    const QString END_BEFORE_PREPROCESSOR("(?:[ \\t]*" + VerilogSyntax::COMMENT + ")?"
        "(?=\\s*" + PREPROCESSOR_COMMAND + ")");

    //! Port declaration ends if next port declaration is found.
    const QString END_BEFORE_NEXT_ITEM("\\s*[,;][ \\t]*(?:"+ VerilogSyntax::COMMENT + ")?");

    //! Port declaration ends at closing parenthesis of ANSI port list.
    const QString END_BEFORE_CLOSE_PAREN("\\s*\\)(?:[ \\t]*" + VerilogSyntax::COMMENT + ")?");

    //! Port declaration ends if no more ports follow the declaration.
    const QString LAST_PORT("(?:[ \\t]*" + VerilogSyntax::COMMENT + ")?(?=\\s*$)");

    //! Port declaration must end with one of the conditions above.
    const QString PORT_DECLARATION_END("(?:" + END_BEFORE_PREPROCESSOR + ")|"
        "(?:" + END_BEFORE_NEXT_ITEM + ")|"
        "(?:" + END_BEFORE_CLOSE_PAREN + ")|"
        "(?:" + LAST_PORT +")");

    //! Verilog ports in both ANSI-C and Verilog-1995 style.
    const QRegularExpression PORT_EXP(LEADING_COMMA + "(" + PORT_DIRECTION + ")\\s+(?:wire\\s+)?(?:(" + PORT_TYPE + ")\\s+)?"
        "(?:signed)?\\s*(?:(" + VerilogSyntax::RANGE +")?\\s*(" + VerilogSyntax::RANGE + "))?\\s*"
        "(" + VerilogSyntax::NAMES + ")(?:" + PORT_DECLARATION_END + ")");

    //! Verilog ports in Verilog-1995 style.
    const QRegularExpression PORT_1995(LEADING_COMMA + "(" + PORT_DIRECTION + ")\\s+"
        "(?:wire\\s+)?(?:(" + PORT_TYPE + ")\\s+)?(" + VerilogSyntax::RANGE + ")?\\s*"
        "(" + VerilogSyntax::NAMES + ")\\s*[;](?:[ \\t]*" + VerilogSyntax::COMMENT + ")?");


    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::VerilogPortParser()
    //-----------------------------------------------------------------------------
    VerilogPortParser::VerilogPortParser(): highlighter_(0), parser_(new AL_KactusAPI::NullParser)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::runParser()
    //-----------------------------------------------------------------------------
    void VerilogPortParser::import(QString const& input, QSharedPointer<AL_IPXACTModels::Component> targetComponent,
	    QSharedPointer<AL_IPXACTModels::ComponentInstantiation> targetComponentInstantiation)
    {
        const int existingPortCount = targetComponent->getPorts() ? targetComponent->getPorts()->size() : 0;
        ALOGD(QStringLiteral("begin inputLen=%1 existingPorts=%2").arg(input.length()).arg(existingPortCount));

        foreach (QSharedPointer<AL_IPXACTModels::Port> existingPort, *targetComponent->getPorts())
        {
            existingPort->setDirection(AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM);
        }

        QStringList portDeclarationList = findPortDeclarations(input);
        ALOGD(QStringLiteral("findPortDeclarations count=%1").arg(portDeclarationList.size()));
        if (!portDeclarationList.isEmpty())
        {
            ALOGD(QStringLiteral("firstDeclaration=%1").arg(portDeclarationList.first().left(120).simplified()));
        }

        foreach (QString portDeclaration, portDeclarationList)
        {
            createPortFromDeclaration(portDeclaration, targetComponent, targetComponentInstantiation);
            highlight(portDeclaration, input);
        }

        int wirePortCount = 0;
        int phantomPortCount = 0;
        int nonWirePortCount = 0;
        if (targetComponent->getPorts())
        {
            for (QSharedPointer<AL_IPXACTModels::Port> const& port : *targetComponent->getPorts())
            {
                if (!port)
                {
                    continue;
                }

                if (!port->getWire())
                {
                    ++nonWirePortCount;
                }
                else if (port->getDirection() == AL_IPXACTModels::DirectionTypes::DIRECTION_PHANTOM)
                {
                    ++phantomPortCount;
                }
                else
                {
                    ++wirePortCount;
                }
            }
        }

        ALOGD(QStringLiteral("end totalPorts=%1 wirePorts=%2 phantomPorts=%3 nonWirePorts=%4")
            .arg(targetComponent->getPorts() ? targetComponent->getPorts()->size() : 0)
            .arg(wirePortCount)
            .arg(phantomPortCount)
            .arg(nonWirePortCount));
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::setHighlighter()
    //-----------------------------------------------------------------------------
    void VerilogPortParser::setHighlighter(Highlighter* highlighter)
    {
        highlighter_ = highlighter;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::setExpressionParser()
    //-----------------------------------------------------------------------------
    void VerilogPortParser::setExpressionParser(QSharedPointer<AL_KactusAPI::ExpressionParser> parser)
    {
        parser_ = parser;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::findPortDeclarations()
    //-----------------------------------------------------------------------------
    QStringList VerilogPortParser::findPortDeclarations(QString const& input) const
    {
        QString inputWithoutIgnoredLines = removeIgnoredLines(input);
        QString portSection = findPortsSection(inputWithoutIgnoredLines);

        ALOGD(QStringLiteral("inputWithoutIgnoredLines len=%1 portSection len=%2")
            .arg(inputWithoutIgnoredLines.length())
            .arg(portSection.length()));

        return portDeclarationsIn(portSection);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::findPortsSection()
    //-----------------------------------------------------------------------------
    QString VerilogPortParser::findPortsSection(QString const& input) const
    {
        bool noValidModule = input.indexOf(VerilogSyntax::MODULE_BEGIN) == -1 || 
            input.indexOf(VerilogSyntax::MODULE_END) == -1;

        if (noValidModule)
        {
            ALOGD(QStringLiteral("no valid module keyword in input len=%1").arg(input.length()));
            return QString();
        }

        const bool useVerilog1995 = hasVerilog1995Ports(input);
        QString portSection;
        if (useVerilog1995)
        {
            portSection = findVerilog1995PortsSectionInModule(input);
            ALOGD(QStringLiteral("port style=1995 sectionLen=%1").arg(portSection.length()));
        }
        else
        {
            portSection = findVerilog2001PortsSection(input);
            ALOGD(QStringLiteral("port style=2001-ansi sectionLen=%1").arg(portSection.length()));
        }

        if (!portSection.isEmpty())
        {
            ALOGD(QStringLiteral("portSection preview=%1").arg(portSection.left(160).simplified()));
        }

        return portSection;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::hasVerilog1995Ports()
    //-----------------------------------------------------------------------------
    bool VerilogPortParser::hasVerilog1995Ports(QString const& input) const
    {
        QString commentsRemoved = input;
        commentsRemoved.remove(QRegularExpression(VerilogSyntax::COMMENT));

        const int portListStart = findStartOfPortList(commentsRemoved);
        const int matchIndex = commentsRemoved.indexOf(PORT_1995, portListStart);
        const bool hasPortsAfterModuleDeclaration = (matchIndex != -1);

        ALOGD(QStringLiteral("portListStart=%1 PORT_1995 matchIndex=%2 result=%3")
            .arg(portListStart)
            .arg(matchIndex)
            .arg(hasPortsAfterModuleDeclaration ? QStringLiteral("true") : QStringLiteral("false")));

        return hasPortsAfterModuleDeclaration;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::findStartOfPortList()
    //-----------------------------------------------------------------------------
    int VerilogPortParser::findStartOfPortList(QString const& input) const
    {
        return input.lastIndexOf('(', input.indexOf(VerilogSyntax::MODULE_BEGIN)) + 1;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::findVerilog1995PortsSectionInModule()
    //-----------------------------------------------------------------------------
    QString VerilogPortParser::findVerilog1995PortsSectionInModule(QString const& input) const
    {    
#ifdef __AL_AWM_MODIFY__

        QString section = input;

        int startOfPortList = section.indexOf(QRegularExpression("[)]\\s*;"), findStartOfPortList(input));
        int endOfModule = section.indexOf(VerilogSyntax::MODULE_END, startOfPortList);

        // Find the *last* PORT_1995 match in [startOfPortList, endOfModule], not the first
        // "port not followed by another port" (which breaks when `ifdef/endif etc. appear between ports).
        int endOfPortList = startOfPortList;
        QRegularExpressionMatchIterator it = PORT_1995.globalMatch(section, startOfPortList);
        while (it.hasNext())
        {
            QRegularExpressionMatch m = it.next();
            if (m.capturedStart() >= endOfModule)
                break;
            endOfPortList = m.capturedEnd();
        }
        endOfPortList = qMin(endOfPortList, endOfModule);

        return section.mid(startOfPortList, endOfPortList - startOfPortList);

#else
        QString section = input;

        int startOfPortList = section.indexOf(QRegularExpression("[)]\\s*;"), findStartOfPortList(input)); 
        int endOfModule = section.indexOf(VerilogSyntax::MODULE_END, startOfPortList);
    
        QRegularExpression lastPort(PORT_1995.pattern() + "(?!\\s*(" + VerilogSyntax::COMMENT + ")?\\s*" + PORT_1995.pattern() + ")");

        int endOfPortList = qMin(lastPort.match(section, startOfPortList).capturedEnd(), endOfModule);

        return section.mid(startOfPortList, endOfPortList - startOfPortList);
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::findVerilog2001PortsSection()
    //-----------------------------------------------------------------------------
    QString VerilogPortParser::findVerilog2001PortsSection(QString const& input) const
    {
        QRegularExpression portsEnd("[)];");

        int portSectionBegin = findStartOfPortList(input);
        int portSectionEnd = input.indexOf(portsEnd, portSectionBegin);

        bool noPortSection = (portSectionBegin == -1 || portSectionEnd == -1);

        if (noPortSection)
        {
            ALOGD(QStringLiteral("noPortSection begin=%1 end=%2").arg(portSectionBegin).arg(portSectionEnd));
            return QString();
        }

        int portSectionLength = portSectionEnd - portSectionBegin;

        ALOGD(QStringLiteral("ansiPortList begin=%1 end=%2 length=%3")
            .arg(portSectionBegin)
            .arg(portSectionEnd)
            .arg(portSectionLength));

        return input.mid(portSectionBegin, portSectionLength);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::removeIgnoredLines()
    //-----------------------------------------------------------------------------
    QString VerilogPortParser::removeIgnoredLines(QString const& portSection) const
    {
        QString portSectionWithoutComments = portSection;
        QRegularExpression multilineComment(VerilogSyntax::MULTILINE_COMMENT);

        return  portSectionWithoutComments.remove(VerilogSyntax::COMMENTLINE).remove(multilineComment);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::portDeclarationsIn()
    //-----------------------------------------------------------------------------
    QStringList VerilogPortParser::portDeclarationsIn(QString const& portSection) const
    {
        QStringList portDeclarations;

        if (!PORT_EXP.isValid())
        {
            ALOGD(QStringLiteral("PORT_EXP invalid error=%1").arg(PORT_EXP.errorString()));
        }

        QRegularExpressionMatchIterator matches = PORT_EXP.globalMatch(portSection);
        while (matches.hasNext())
        {
            portDeclarations.append(matches.next().captured());
        }

        ALOGD(QStringLiteral("PORT_EXP matchCount=%1 portSectionLen=%2")
            .arg(portDeclarations.size())
            .arg(portSection.length()));

        if (!portDeclarations.isEmpty())
        {
            ALOGD(QStringLiteral("firstMatch=%1 lastMatch=%2")
                .arg(portDeclarations.first().left(100).simplified())
                .arg(portDeclarations.last().left(100).simplified()));
        }

        return portDeclarations;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::createPortFromDeclaration()
    //-----------------------------------------------------------------------------
    void VerilogPortParser::createPortFromDeclaration(QString const& portDeclaration,
        QSharedPointer<AL_IPXACTModels::Component> targetComponent,
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> targetComponentInstantiation) const
    {
        AL_IPXACTModels::DirectionTypes::Direction direction = parseDirection(portDeclaration);

        QString type = PORT_EXP.match(portDeclaration).captured(2);
        if (type.compare(QLatin1String("signed")) == 0)
        {
            type.clear();
        }

        QString typeDefinition;

        QPair<QString, QString> vectorBounds = parseVectorBounds(portDeclaration, targetComponent);
        QPair<QString, QString> arrayBounds = parseArrayBounds(portDeclaration, targetComponent);

        QStringList portNames = parsePortNames(portDeclaration);

        QString description = parseDescription(portDeclaration);

        for(QString const& name : portNames)
        {
            QSharedPointer<AL_IPXACTModels::Port> port;
            if (targetComponent->hasPort(name))
            {
                port = targetComponent->getPort(name);
                typeDefinition = port->getTypeDefinition(type);
            }
            else
            {
                port = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port());
                targetComponent->getPorts()->append(port);
            }

            port->setName(name);
            port->setDirection(direction);
            port->setLeftBound(vectorBounds.first);
            port->setRightBound(vectorBounds.second);
            port->setTypeName(type);
            port->setTypeDefinition(type, typeDefinition);
            port->setArrayLeft(arrayBounds.first);
            port->setArrayRight(arrayBounds.second);
            port->setDescription(description);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::highlight()
    //-----------------------------------------------------------------------------
    void VerilogPortParser::highlight(QString const& portDeclaration, QString const& componentDeclaration)
    {
        if (highlighter_)
        {
            highlighter_->applyHighlight(portDeclaration, ImportColors::PORT, componentDeclaration);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::parseDirection()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::DirectionTypes::Direction VerilogPortParser::parseDirection(QString const& portDeclaration) const
    {
        QString directionString = PORT_EXP.match(portDeclaration).captured(1);

        AL_IPXACTModels::DirectionTypes::Direction portDirection = AL_IPXACTModels::DirectionTypes::DIRECTION_INVALID;
        if (directionString == QLatin1String("input"))
        {
            portDirection = AL_IPXACTModels::DirectionTypes::IN;
        }
        else if (directionString == QLatin1String("output"))
        {
            portDirection = AL_IPXACTModels::DirectionTypes::OUT;
        }
        else if(directionString == QLatin1String("inout"))
        {
            portDirection = AL_IPXACTModels::DirectionTypes::INOUT;
        }

        return portDirection;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::parseArrayBounds()
    //-----------------------------------------------------------------------------
    QPair<QString, QString> VerilogPortParser::parseArrayBounds(QString const& portDeclaration,
	    QSharedPointer<AL_IPXACTModels::Component> targetComponent) const
    {
        QString vectorBounds = PORT_EXP.match(portDeclaration).captured(3);

        return parseLeftAndRight(vectorBounds, targetComponent);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::parseLeftAndRight()
    //-----------------------------------------------------------------------------
    QPair<QString, QString> VerilogPortParser::parseLeftAndRight(QString const& bounds,
	    QSharedPointer<AL_IPXACTModels::Component> targetComponent) const
    {
        auto leftBound = QString();
        auto rightBound = QString();

        if (!bounds.isEmpty())
        {
            // If there is a ternary operator, special handling is required.
            QRegularExpressionMatch matchTernary = VerilogSyntax::TERNARY_LEFT.match(bounds);
            if (matchTernary.hasMatch())
            {
                QString tempBounds(bounds);
                QString placeholder("");
                for (int i = 0; i <= matchTernary.lastCapturedIndex(); ++i)
                {
                    QString captured = matchTernary.captured(i);
                    // Removed captured text.
                    placeholder.resize(captured.length(), ' ');
                    tempBounds.replace(captured, placeholder);
                }
                auto boundsPos = tempBounds.lastIndexOf(QLatin1String(":"));
                leftBound = bounds.left(boundsPos).remove('[');
                rightBound = bounds.right(bounds.length() - boundsPos - 1).remove(']');
            }
            else
            {
                leftBound = VerilogSyntax::CAPTURING_RANGE.match(bounds).captured(1);
                rightBound = VerilogSyntax::CAPTURING_RANGE.match(bounds).captured(2);
            }

            bool leftValid = false;
            parser_->parseExpression(leftBound, &leftValid);
            if (leftValid == false)
            {
                leftBound = replaceNameReferencesWithIds(leftBound, targetComponent);
            }

            bool rightValid = false;
            parser_->parseExpression(rightBound, &rightValid);
            if (rightValid == false)
            {
                rightBound = replaceNameReferencesWithIds(rightBound, targetComponent);
            }
        }

        return qMakePair(leftBound, rightBound);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::parseVectorBounds()
    //-----------------------------------------------------------------------------
    QPair<QString, QString> VerilogPortParser::parseVectorBounds(QString const& portDeclaration,
	    QSharedPointer<AL_IPXACTModels::Component> targetComponent) const
    {
        QString vectorBounds = PORT_EXP.match(portDeclaration).captured(4);

        return parseLeftAndRight(vectorBounds, targetComponent);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::replaceNameReferencesWithIds()
    //-----------------------------------------------------------------------------
    QString VerilogPortParser::replaceNameReferencesWithIds(QString const& expression, 
        QSharedPointer<AL_IPXACTModels::Component> targetComponent) const
    {
        QString result = expression;

            foreach (QSharedPointer<AL_IPXACTModels::Parameter> define, *targetComponent->getParameters())
            {
                QRegularExpression macroUsage("`?" + define->name() + "\\b");
                if (macroUsage.match(result).hasMatch())
                {
                    result.replace(macroUsage, define->getValueId());

                    for(int i = 0; i < expression.count(macroUsage); i++)
                    {
                        define->increaseUsageCount();
                    }
                }
            }

        return result;
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::parsePortNames()
    //-----------------------------------------------------------------------------
    QStringList VerilogPortParser::parsePortNames(QString const& portDeclaration) const
    {
        QString names = PORT_EXP.match(portDeclaration).captured(5);
    

        return names.split(QRegularExpression(QStringLiteral("\\s*[,]\\s*")), Qt::SkipEmptyParts);
    }

    //-----------------------------------------------------------------------------
    // Function: VerilogPortParser::parseDescription()
    //-----------------------------------------------------------------------------
    QString VerilogPortParser::parseDescription(QString const& portDeclaration) const
    {
        QRegularExpression commentExp(VerilogSyntax::COMMENT);
        return commentExp.match(portDeclaration).captured(1).trimmed();
    }



} // namespace AL_Plugins