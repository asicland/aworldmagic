//-----------------------------------------------------------------------------
// File: AdHocTieOffBoundsChangeCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 27.04.2017
//
// Description:
// Undo command for changing tie off left and right bounds in the ad hoc editor.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/HWDesign/undoCommands/AdHocTiedValueCommand.h>

#include <UI/HWDesign/undoCommands/AdHocBoundsChangeCommand.h>

class AdHocConnection;





namespace AL_UI
{
    class AdHocItem;
    class HWDesignDiagram;

    //-----------------------------------------------------------------------------
    //! Undo command for changing tie off left and right bounds in the ad hoc editor.
    //-----------------------------------------------------------------------------
    class AdHocTieOffBoundsChangeCommand : public AdHocTiedValueCommand, public AdHocBoundsChangeCommand
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] portItem            The selected port item.
         *      @param [in] newLeftValue        New value for the left bound of the tie off.
         *      @param [in] newRightValue       New value for the right bound of the tie off.
         *      @param [in] tieOffConnection    Connection containing the tie off.
         *      @param [in] designDiagram       Diagram containing the HW design.
         *      @param [in] parent              The parent command.
         */
        AdHocTieOffBoundsChangeCommand(AdHocItem* portItem, QString const& newLeftValue, QString const& newRightValue,
            QSharedPointer<AL_IPXACTModels::AdHocConnection> tieOffConnection, HWDesignDiagram* designDiagram,
            QUndoCommand* parent = 0);

        /*!
         *  The destructor.
         */
        ~AdHocTieOffBoundsChangeCommand();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    private:
    
        // Disable copying.
        AdHocTieOffBoundsChangeCommand(AdHocTieOffBoundsChangeCommand const& rhs);
        AdHocTieOffBoundsChangeCommand& operator=(AdHocTieOffBoundsChangeCommand const& rhs);
    };

}; // end of 'namespace AL_UI'

