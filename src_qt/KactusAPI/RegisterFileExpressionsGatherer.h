#pragma once

#include <KactusAPI/BuildOptionsH.h>



namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Gathers expressions from a register file and its registers
    //-----------------------------------------------------------------------------
    //class KACTUS2_API RegisterFileExpressionsGatherer
    class AL_KactusAPI_EXPORT RegisterFileExpressionsGatherer
    {

    public:

        /*!
         *  The constructor.
         */
        RegisterFileExpressionsGatherer();

        /*!
         *  The destructor.
         */
        virtual ~RegisterFileExpressionsGatherer() = default;

        //! No copying
        RegisterFileExpressionsGatherer(const RegisterFileExpressionsGatherer& other) = delete;

        //! No assignment
        RegisterFileExpressionsGatherer& operator=(const RegisterFileExpressionsGatherer& other) = delete;

        /*!
         *  Get the expressions from a given register file.
         *
         *      @param [in] currentRegister     The given register file.
         *
         *      @return A list containing all the expressions used in a register file.
         */
        QStringList getExpressions(QSharedPointer<AL_IPXACTModels::RegisterFile> currentRegisterFile) const;

    };

} // end of 'namespace AL_KactusAPI'

