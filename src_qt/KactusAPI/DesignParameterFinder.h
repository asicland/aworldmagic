//-----------------------------------------------------------------------------
// File: DesignParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.04.2022
//
// Description:
// The implementation for finding parameters for designs.
//-----------------------------------------------------------------------------

#pragma once







class ConfigurableElementValue;
class DesignInstantiation;

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! The implementation for finding parameters for designs.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API DesignParameterFinder : public ListParameterFinder
    class AL_KactusAPI_EXPORT DesignParameterFinder : public ListParameterFinder
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] designInstantiation     The design instantiation whose parameters are being searched for.
         */
        DesignParameterFinder(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation);

        /*!
         *  The destructor.
         */
        virtual ~DesignParameterFinder() = default;

        /*!
         *  Finds the value of the parameter with the given id.
         *
         *      @param [in] id      The id of the parameter to search for.
         *
         *      @return The value of the parameter.
         */
        virtual QString valueForId(QString const& id) const;

    private:

        //! No copying. No assignment.
        DesignParameterFinder(const DesignParameterFinder& other);
        DesignParameterFinder& operator=(const DesignParameterFinder& other);

        //! A list of configurable element values
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > configurableElementValues_;
    };

}; // end of 'namespace AL_KactusAPI'

