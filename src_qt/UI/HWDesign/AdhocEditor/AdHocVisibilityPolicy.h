//-----------------------------------------------------------------------------
// File: AdHocVisibilityPolicy.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 09.05.2016
//
// Description:
// Policy handler for ad hoc port visibilities.
//-----------------------------------------------------------------------------

#pragma once



class AdHocConnection;


namespace AL_UI
{
    class AdHocEnabled;

    //-----------------------------------------------------------------------------
    //! Policy handler for ad hoc port visibilities.
    //-----------------------------------------------------------------------------
    class AdHocVisibilityPolicy
    {

    public:

	    /*!
         *  The constructor.
	     */
	    AdHocVisibilityPolicy();
	
	    /*!
         *  The destructor.
         */
	    ~AdHocVisibilityPolicy();

        /*!
         *  Sets the ad-hoc port visibility data source being edited.
         *
         *      @param [in] dataSource      The data source.
         *      @param [in] connections     List of ad hoc connections within the design.
         */
        void setDataSource(AdHocEnabled* dataSource,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection> > > connections);

        /*!
         *  Check if the visibility can be changed for the selected port.
         *
         *      @param [in] port    The selected port.
         *
         *      @return True, if the visibility can be changed, false otherwise.
         */
        bool canChangeVisibility(QSharedPointer<AL_IPXACTModels::Port> port) const;

        /*!
         *  Check if the selected port has connections.
         *
         *      @param [in] port    The selected port.
         *
         *      @return True, if the selected port has been connected, otherwise false.
         */
        bool portHasConnections(QSharedPointer<AL_IPXACTModels::Port> port) const;

        /*!
         *  Check if the selected port has a tie off value.
         *
         *      @param [in] port    The selected port.
         *
         *      @return True, if the selected port has a tie off value, otherwise false.
         */
        bool portHasTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const;

        /*!
         *  Check if the selected port is determined to be visible within the containing component.
         *
         *      @param [in] portName    The name of the port.
         *
         *      @return True, if the selected port is determined to be visible, otherwise false.
         */
        bool isPortAdhocVisible(QString const& portName) const;

        AdHocEnabled* getDataSource();

    private:

        // Disable copying.
        AdHocVisibilityPolicy(AdHocVisibilityPolicy const& rhs);
        AdHocVisibilityPolicy& operator=(AdHocVisibilityPolicy const& rhs);

        /*!
         *  Get a connection containing the tie off value of the selected port.
         *
         *      @param [in] port    The selected port.
         *
         *      @return A connection containing the tie off value of the selected port. Empty pointer if no
         *              connection is found.
         */
        QSharedPointer<AL_IPXACTModels::AdHocConnection> getTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const;

        QSharedPointer<AL_IPXACTModels::AdHocConnection> getInstanceTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const;

        QSharedPointer<AL_IPXACTModels::AdHocConnection> getTopComponentTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The component whose ad-hoc port visibility is being edited.
        AdHocEnabled* dataSource_;

        //! A list of ad hoc connections within the design.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection> > > adhocConnections_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

