//-----------------------------------------------------------------------------
// File: AdHocBoundsChangeCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.05.2017
//
// Description:
// Undo command for changing left and right bounds of an ad hoc port.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

class PortReference;
class PartSelect;

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Undo command for changing left and right bounds of an ad hoc port.
    //-----------------------------------------------------------------------------
    class AdHocBoundsChangeCommand : public QObject, public QUndoCommand
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] referencedPort  The changed ad hoc port.
         *      @param [in] newLeftBound    New value for the left bound of the tie off.
         *      @param [in] newRightBound   New value for the right bound of the tie off.
         *      @param [in] parent          The parent command.
         */
        AdHocBoundsChangeCommand(QSharedPointer<AL_IPXACTModels::PortReference> referencedPort, QString const& newLeftBound,
            QString const& newRightBound, QUndoCommand* parent = 0);

        /*!
         *  The destructor.
         */
        ~AdHocBoundsChangeCommand();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:
    
        /*!
         *  Informs of new references created from the selected expression.
         *
         *      @param [in] expression  The selected expression.
         */
        void increaseReferences(QString const& expression);

        /*!
         *  Informs of old references created from the selected expression.
         *
         *      @param [in] expression  The selected expression.
         */
        void decreaseReferences(QString const& expression);

        /*!
         *  Informs of the need to refresh the ad hoc editors.
         */
        void refreshEditors();

    private:
    
        // Disable copying.
        AdHocBoundsChangeCommand(AdHocBoundsChangeCommand const& rhs);
        AdHocBoundsChangeCommand& operator=(AdHocBoundsChangeCommand const& rhs);

        /*!
         *  Setup the part select for the selected port reference.
         *
         *      @param [in] newLeftValue    New value for the left bound.
         *      @param [in] newRightValue   New value for the right bound.
         */
        void setupPartSelectForPortReference(QString const& newLeftValue, QString const& newRightValue);

        /*!
         *  Set a new part select for the referenced port.
         *
         *      @param [in] partSelect  The new part select.
         */
        void setPartSelectForReferencedPort(QSharedPointer<AL_IPXACTModels::PartSelect> partSelect);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The selected port.
        QSharedPointer<AL_IPXACTModels::PortReference> referencedPort_;

        //! The old part select of the referenced port.
        QSharedPointer<AL_IPXACTModels::PartSelect> oldPartSelect_;

        //! The new part select of the referenced port.
        QSharedPointer<AL_IPXACTModels::PartSelect> newPartSelect_;
    };

}; // end of 'namespace AL_UI'

