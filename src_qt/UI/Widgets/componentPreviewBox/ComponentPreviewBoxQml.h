//-----------------------------------------------------------------------------
// File: ComponentPreviewBoxQml.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 1.8.2011
//
// Description:
// Component preview box for visualizing HW components.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Editor/ComponentEditor/ItemVisualizer.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! ComponentPreviewBoxQml class.
    //-----------------------------------------------------------------------------
    class ComponentPreviewBoxQml : public QObject
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] lh         The library interface.
         *      @param [in] parent     The parent widget.
         */
        ComponentPreviewBoxQml(AL_KactusAPI::LibraryInterface* lh, QObject* parent);

        /*!
         *  Destructor.
         */
        ~ComponentPreviewBoxQml() override = default;

        // Disable copying.
        ComponentPreviewBoxQml(ComponentPreviewBoxQml const& rhs) = delete;
        ComponentPreviewBoxQml& operator=(ComponentPreviewBoxQml const& rhs) = delete;

        /*!
         *  Sets the component that will be visualized.
         *
         *      @param [in] component  The component to visualize.
         */
        void setComponent(QSharedPointer<AL_IPXACTModels::Component> component);

        /*!
         *  Sets the component that will be visualized.
         *
         *      @param [in] component  The component to visualize.
         */
        void setComponent(AL_KactusAPI::LibraryInterface* lh, QSharedPointer<AL_IPXACTModels::Component> component);

        /*!
         *  Updates the preview.
         */
        void updatePreview();

        /*!
         *  Updates the preview.
         */
        void updatePreview(AL_KactusAPI::LibraryInterface* lh);

        /*!
         *  Get the bounding rect of all items on the scene.
         *
         *      @return The rect that bounds all items.
         */
        QRectF itemsBoundingRect() const;

        /*!
         *  Get the graphics scene.
         *
         *      @return The graphics scene used by the preview.
         */
        QGraphicsScene* scene() const;

        /*!
         *  Set the preview interactive i.e. user can move interfaces.
         *
         *      @param [in] interactive  Interactive or view-only.
         */
        void setInteractive(bool interactive);



    public slots:

        /*! 
         * Sets the component that will be visualized.
         * 
         *		@param [in] vlnv The vlnv of the component. If vlnv does not belong
         *		to component then the preview box is cleared.
         */
        void setComponent(const VLNV& vlnv);

        /*!
         * Sets the component that will be visualized.
         *
         *		@param [in] vlnv The vlnv of the component. If vlnv does not belong
         *		to component then the preview box is cleared.
         */
        void setComponent(AL_KactusAPI::LibraryInterface* lh, const VLNV& vlnv);

    signals:
        //! Emitted when the terminal arrangement has changed.
        void endpointsRearranged();

    private:

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The library interface.
        AL_KactusAPI::LibraryInterface* lh_;

        //! The component to visualize.
        QSharedPointer<AL_IPXACTModels::Component> component_ = nullptr;

        //QGraphicsView* view_;

    public:
        //! The graphics scene.
        QGraphicsScene* scene_;

    };

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

