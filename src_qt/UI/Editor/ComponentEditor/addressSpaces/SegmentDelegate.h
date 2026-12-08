#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/common/ExpressionDelegate.h>
#include <KactusAPI/ParameterFinder.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: SegmentDelegate.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 11.05.2015
//
// Description:
// Delegate class for segments within an address space.
//-----------------------------------------------------------------------------




//-----------------------------------------------------------------------------
// Function: SegmentDelegate::SegmentDelegate()
//-----------------------------------------------------------------------------
class SegmentDelegate : public ExpressionDelegate
{
    Q_OBJECT

public:
    /*!
     *  The constructor.
     *
     *    @param [in] completionModel     Model containing the completions used in expression editor.
     *    @param [in] parameterFinder     The parameter finder to use for for expression editor.
     *    @param [in] parent              The parent object.
     */
    SegmentDelegate(QCompleter* parameterNameCompleter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QObject* parent);

    //! The destructor.
    virtual ~SegmentDelegate() = default;

    // Disable copying.
    SegmentDelegate(SegmentDelegate const& rhs) = delete;
    SegmentDelegate& operator=(SegmentDelegate const& rhs) = delete;

protected:

    /*!
     *  Checks if the given column supports expressions in the editor.
     *
     *    @param [in] column   The column to check.
     *
     *    @return True, if the cells in the column allow expressions, otherwise false.
     */
    bool columnAcceptsExpression(int column) const final;

    //! Gets the description column.
    int descriptionColumn() const final;

};


} // namespace AL_UI
