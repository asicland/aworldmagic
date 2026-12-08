//-----------------------------------------------------------------------------
// File: HWColumn.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 4.4.2011
//
// Description:
// Diagram column class.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/Common/ColumnTypes.h>

#include <UI/Common/graphicsItems/GraphicsItemTypes.h>
#include <UI/Common/graphicsItems/GraphicsColumn.h>



namespace AL_UI
{

    class GraphicsConnection;

    //-----------------------------------------------------------------------------
    //! HWColumn class.
    //-----------------------------------------------------------------------------
    class HWColumn : public GraphicsColumn
    {
        Q_OBJECT

    public:
        enum { Type = GFX_TYPE_DIAGRAM_COLUMN };

        /*!
         *  Constructor.
         *
         *      @param [in] desc    The column description.
         *      @param [in] layout  The parent column layout.
         */
        HWColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> desc, GraphicsColumnLayout* layout);

        /*!
         *  Destructor.
         */
        virtual ~HWColumn();

        int type() const { return Type; }

    protected:
        /*!
         *  Returns true if the given item is allowed to reside in the column based on the allowed items.
         *
         *      @param [in] item          The item.
         *      @param [in] allowedItems  The allowed items flags.
         */
        virtual bool isItemAllowed(QGraphicsItem* item, unsigned int allowedItems) const;

        /*!
         *  Prepares for column move.
         */
        virtual void prepareColumnMove();

        /*!
         *  Creates an undo command for the column move.
         *
         *      @return The created undo command.
         */
        virtual QSharedPointer<QUndoCommand> createMoveUndoCommand();

    private:
        // Disable copying.
        HWColumn(HWColumn const& rhs);
        HWColumn& operator=(HWColumn const& rhs);
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

