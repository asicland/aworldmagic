//-----------------------------------------------------------------------------
// File: ComponentInstanceParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 13.01.2017
//
// Description:
// The implementation for finding parameters for component instance.
//-----------------------------------------------------------------------------

#pragma once








class ComponentInstance;
class Parameter;

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! The implementation for finding parameters for component instance.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API ComponentInstanceParameterFinder : public ParameterCache
    class AL_KactusAPI_EXPORT ComponentInstanceParameterFinder : public ParameterCache
    {
        Q_OBJECT

    public:

        /*!
         *  Constructor.
         *
         *      @param [in] componentInstance	The component instance whose parameters are being searched for.
	     *      @param [in] component		    The instantiated component.
         */
        ComponentInstanceParameterFinder(QSharedPointer<const AL_IPXACTModels::ComponentInstance> componentInstance,
            QSharedPointer<const AL_IPXACTModels::Component> component);

        /*!
         *  Destructor.
         */
        virtual ~ComponentInstanceParameterFinder();
    
        /*!
         *  Finds the value of the parameter with the given id.
         *
         *      @param [in] id      The id of the parameter to search for.
         *
         *      @return The value of the parameter.
         */
        virtual QString valueForId(QString const& id) const;

    private:

	    //! No copying
        ComponentInstanceParameterFinder(const ParameterCache& other);
	    //! No assignment
        ComponentInstanceParameterFinder& operator=(const ParameterCache& other);

        // The component instance whose parameters are being searched for.
        QSharedPointer<const AL_IPXACTModels::ComponentInstance> componentInstance_;
    };

}; // end of 'namespace AL_KactusAPI'

