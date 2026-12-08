#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentPreviewBox.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 1.8.2011
//
// Description:
// Component preview box for visualizing HW components.
//-----------------------------------------------------------------------------
#include "ComponentPreviewBox.h"

#include <UI/SystemDesign/SWComponentItem.h>
#include <UI/HWDesign/HWComponentItem.h>
#include <UI/Common/diagramgrid.h>

//! The minimum size for the preview box.
static const int MIN_BOX_HEIGHT = 120;

//-----------------------------------------------------------------------------

namespace
{
    //-----------------------------------------------------------------------------
    //! GridScene class.
    //-----------------------------------------------------------------------------
    class GridScene : public QGraphicsScene
    {
    public:
        /*!
         *  Constructor.
         */
        GridScene(QWidget* parent) : QGraphicsScene(parent) {}

        /*!
         *  Destructor.
         */
        ~GridScene() {}

    protected:
        //! Draw the scene background.
        void drawBackground(QPainter* painter, QRectF const& rect);
    };

    //-----------------------------------------------------------------------------
    // Function: drawBackground()
    //-----------------------------------------------------------------------------
    void GridScene::drawBackground(QPainter* painter, QRectF const& rect)
    {
        painter->setWorldMatrixEnabled(true);
        painter->setBrush(Qt::lightGray);

        qreal left = int(rect.left()) - (int(rect.left()) % AL_UI::GridSize );
        qreal top = int(rect.top()) - (int(rect.top()) % AL_UI::GridSize );

        for (qreal x = left; x < rect.right(); x += AL_UI::GridSize )
        {
            for (qreal y = top; y < rect.bottom(); y += AL_UI::GridSize )
            {
                painter->drawPoint(x, y);
            }
        }
    }
}

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::ComponentPreviewBox()
    //-----------------------------------------------------------------------------
    ComponentPreviewBox::ComponentPreviewBox(AL_KactusAPI::LibraryInterface* lh, QWidget* parent):
    ItemVisualizer(parent),
        lh_(lh),
        view_(new QGraphicsView(parent)),
        scene_(new GridScene(view_))
    {
        // Create the scene.
        view_->setScene(scene_);
        view_->centerOn(0, 0);

        setMinimumHeight(MIN_BOX_HEIGHT);

        // Disable interactivity by default.
        view_->setInteractive(false);

        auto layout = new QVBoxLayout(this);
        layout->addWidget(view_);
        layout->setContentsMargins(0, 0, 0, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::updatePreview()
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::updatePreview()
    {
        // Re-create the scene.
        delete scene_;
        scene_ = new GridScene(view_);
        view_->setScene(scene_);

        if (component_ != 0)
        {
            ComponentItem* item = 0;

            if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
            {

                QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance());
                componentInstance->setInstanceName(component_->getVlnv().getName());
                componentInstance->setComponentRef(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                    new AL_IPXACTModels::ConfigurableVLNVReference(component_->getVlnv())));

                item = new HWComponentItem(lh_, lh_, componentInstance, component_);
            }
            else if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
            {
                QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance(new AL_IPXACTModels::ComponentInstance());
                swInstance->setInstanceName(component_->getVlnv().getName());
                swInstance->setComponentRef(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                    new AL_IPXACTModels::ConfigurableVLNVReference(component_->getVlnv())));

                item = new SWComponentItem(lh_, lh_, component_, swInstance);
            }

            if (item != 0)
            {
                connect(item, SIGNAL(endpointMoved(ConnectionEndpoint*)), this, SIGNAL(endpointsRearranged()));
                scene_->addItem(item);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::updatePreview(AL_KactusAPI::LibraryInterface* lh)
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::updatePreview(AL_KactusAPI::LibraryInterface* lh)
    {
        // Re-create the scene.
        delete scene_;
        scene_ = new GridScene(view_);
        view_->setScene(scene_);

        if (component_ != 0)
        {
            ComponentItem* item = 0;

            if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
            {

                QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance());
                componentInstance->setInstanceName(component_->getVlnv().getName());
                componentInstance->setComponentRef(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                    new AL_IPXACTModels::ConfigurableVLNVReference(component_->getVlnv())));

                item = new HWComponentItem(lh, lh, componentInstance, component_);
            }
            else if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
            {
                QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance(new AL_IPXACTModels::ComponentInstance());
                swInstance->setInstanceName(component_->getVlnv().getName());
                swInstance->setComponentRef(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                    new AL_IPXACTModels::ConfigurableVLNVReference(component_->getVlnv())));

                item = new SWComponentItem(lh, lh, component_, swInstance);
            }

            if (item != 0)
            {
                connect(item, SIGNAL(endpointMoved(ConnectionEndpoint*)), this, SIGNAL(endpointsRearranged()));
                scene_->addItem(item);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::setComponent()
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::setComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        component_ = component;
        updatePreview();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::setComponent()
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::setComponent(AL_KactusAPI::LibraryInterface* lh, QSharedPointer<AL_IPXACTModels::Component> component)
    {
        component_ = component;
        updatePreview(lh);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::setComponent()
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::setComponent( const VLNV& vlnv )
    {
        QSharedPointer<AL_IPXACTModels::Component> component;
        
        // if the vlnv belongs to a component
        if (lh_->getDocumentType(vlnv) == VLNV::COMPONENT)
        {
            component = lh_->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();
        }
        setComponent(component);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::setComponent()
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::setComponent( AL_KactusAPI::LibraryInterface* lh, const VLNV& vlnv )
    {
        QSharedPointer<AL_IPXACTModels::Component> component;

        // if the vlnv belongs to a component
        if (lh->getDocumentType(vlnv) == VLNV::COMPONENT)
        {
            component = lh->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();
        }
        setComponent(lh, component);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::itemsBoundingRect()
    //-----------------------------------------------------------------------------
    QRectF ComponentPreviewBox::itemsBoundingRect() const
    {
        return scene_->itemsBoundingRect();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::scene()
    //-----------------------------------------------------------------------------
    QGraphicsScene* ComponentPreviewBox::scene() const
    {
        return scene_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentPreviewBox::setInteractive()
    //-----------------------------------------------------------------------------
    void ComponentPreviewBox::setInteractive(bool interactive)
    {
        view_->setInteractive(interactive);
    }

}; // end of 'namespace AL_UI'
