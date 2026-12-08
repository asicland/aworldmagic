//-----------------------------------------------------------------------------
// File: ChoiceReader.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 21.09.2015
//
// Description:
// Reader class for IP-XACT Choice element.
//-----------------------------------------------------------------------------

#pragma once

#include "Choice.h"


namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Reader class for IP-XACT Choice element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT ChoiceReader : public QObject
class AL_IPXACTModels_EXPORT ChoiceReader : public QObject
{
    Q_OBJECT

public:

    /*!
     *  The constructor.
     *
     *      @param [in] parent  The owner of this reader.
     */
    ChoiceReader(QObject* parent = 0);

    /*!
     *  The destructor.
     */
    ~ChoiceReader();

    /*!
     *  Creates a new Choice from a given Choice node.
     *
     *      @param [in] choiceNode    XML description of the choice.
     */
    QSharedPointer<Choice> createChoiceFrom(QDomNode const& choiceNode) const;

private:

    //! No copying allowed.
    ChoiceReader(ChoiceReader const& rhs);
    ChoiceReader& operator=(ChoiceReader const& rhs);
};

} // namespace AL_IPXACTModels

