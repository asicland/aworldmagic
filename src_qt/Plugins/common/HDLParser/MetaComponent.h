//-----------------------------------------------------------------------------
// File: MetaComponent.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 03.02.2017
//
// Description:
// Class used to parse relevant information from IP-XACT component for HDL generation.
//-----------------------------------------------------------------------------
#pragma once

#include <Plugins/common/HDLParser/HDLParserCommon.h>
class MessageMediator;

namespace AL_Plugins
{

    //-----------------------------------------------------------------------------
    // Class used to parse relevant information from IP-XACT component for HDL generation.
    //-----------------------------------------------------------------------------
    class MetaComponent
    {
    public:
    
	    /*!
	     *  The constructor.
         *
         *      @param [in] messages            For message output.
	     *      @param [in] component           The instantiated component.
         *      @param [in] activeView          The active view for the component.
	     */
        MetaComponent(MessageMediator* messages, QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::View> activeView);

	    //! The destructor.
	    virtual ~MetaComponent() = default;
    
        // Disable copying.
        MetaComponent(MetaComponent const& rhs) = delete;
        MetaComponent& operator=(MetaComponent const& rhs) = delete;

        /*!
         *  Formats the parameters, ports and remap states, so that they are writable HDL.
         */
        void formatComponent();
    
        /*!
         *  Returns the associated component.
         */
        QSharedPointer<AL_IPXACTModels::Component> getComponent() const { return component_; }
    
        /*!
         *  Returns the active view.
         */
        QSharedPointer<AL_IPXACTModels::View> getActiveView() const { return activeView_; }

        /*!
         *  Returns list of culled parameters
         */
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > getParameters() { return parameters_; }

        /*!
         *  Returns list of culled module parameters
         */
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > getModuleParameters() { return moduleParameters_; }

        /*!
         *  Returns list of resolved meta parameters
         */
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > getMetaParameters() { return metaParameters_; }

        /*!
         *  Returns list of culled ports.
         */
        QSharedPointer<QMap<QString,QSharedPointer<MetaPort> > > getPorts() { return ports_; }
    
        /*!
         *  Returns name of the associated HDL module.
         */
        QString getModuleName() const { return moduleName_; }

        /*!
         *  Sets name of the associated HDL module.
         */
        void setModuleName(QString const& name) { moduleName_ = name; }
    
        /*!
         *  Returns list of formatted remap states.
         */
        QSharedPointer<QList<QSharedPointer<FormattedRemapState> > > getRemapStates() const { return remapStates_; }

        /*!
         *  Returns list of culled file sets
         */
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > getFileSets() { return fileSets_; }

        /*!
        *  Sorts list of parameters based on their interdependencies.
        *
        *      @param [out] parameters         The list containing the parameters that will be sorted.
        */
        static void sortParameters(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters);

    protected:

        void parseMetaParameters();

        //! The messages.
        MessageMediator* messages_;

    private:

        /*!
        *  Parses and copies parameter declarations of the component and active instantiation if any exists.
        */
        virtual void parseParameters();

        /*!
        *  Formats the found parameter declarations.
        */
        void formatParameters(AL_KactusAPI::ExpressionFormatter const& formatter);

    
        /*!
         *  Associates the meta object file sets pointed by the active component instance.
         */
        virtual void parsesFileSets();

    
        /*!
         *  Culls and formats the ports of the component.
         */
        virtual void formatPorts(AL_KactusAPI::ExpressionFormatter const& formatter);

        /*!
         *  Goes through the remap states, connects remaps to correct ports.
         */
        void parseRemapStates(AL_KactusAPI::ExpressionFormatter const& formatter);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The matching IP-XACT component.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The active view of the instance.
        QSharedPointer<AL_IPXACTModels::View> activeView_;

        //! The parameters, which are either formatted or completely parsed.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters_;
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > moduleParameters_;

        //! These parameters are actually generated.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > metaParameters_;

        //! The ports of the component keyed with its physical name.
        QSharedPointer<QMap<QString,QSharedPointer<MetaPort> > > ports_;

        //! The filesets referred by the activeInstantiation_;
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > fileSets_;

        //! The module name for HDL.
        QString moduleName_;

        //! The component instantiation referred by the active view.
        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> activeInstantiation_;

        //! The formatted remap states.
        QSharedPointer<QList<QSharedPointer<FormattedRemapState> > > remapStates_;
    };

} // namespace AL_Plugins


