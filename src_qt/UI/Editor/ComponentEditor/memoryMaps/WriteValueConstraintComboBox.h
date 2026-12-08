//-----------------------------------------------------------------------------
// File: WriteValueConstraintComboBox.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 28.04.2015
//
// Description:
// Combo box for the write value constraint of a field.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Combo box for the write value constraint of a field.
    //-----------------------------------------------------------------------------
    class WriteValueConstraintComboBox : public QComboBox
    {
        Q_OBJECT

    public:

        /*!
	     *  The constructor.
	     *
	     *      @param [in] writeConstraint     Pointer to the write constraint being edited.
	     *      @param [in] parent              Pointer to the owner of the group box.
	     */
	    WriteValueConstraintComboBox(QSharedPointer<AL_IPXACTModels::WriteValueConstraint> writeConstraint, QWidget* parent);

        /*!
         *  The destructor.
         */
        virtual ~WriteValueConstraintComboBox();

        void setWriteValueConstraint(QSharedPointer<AL_IPXACTModels::WriteValueConstraint> constraint);
   
        private slots:

        /*!
         *  Sets the type for the write constraint.
         *
         *      @param [in] newIndex    The index of the selected write constraint type.
         */
        void onIndexChanged(int newIndex);

    private:
	
	    //! No copying.
        WriteValueConstraintComboBox(const WriteValueConstraintComboBox& other);

	    //! No assignment.
        WriteValueConstraintComboBox& operator=(const WriteValueConstraintComboBox& other);

	    //! Pointer to the write constraint being edited.
	    QSharedPointer<AL_IPXACTModels::WriteValueConstraint> writeConstraint_;
    };

}; // end of 'namespace AL_UI'

