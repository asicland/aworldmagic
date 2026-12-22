//-----------------------------------------------------------------------------
// File: DesignWidgetEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 12.6.2012
//
// Description:
// Base class for all design widgets.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include "DesignWidgetEx.h"

#include "ComponentDesignDiagramEx.h"

#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/Design/Design.h>

#include <KactusAPI/LibraryInterface.h>

#include <IPXACTModels/Component/AbstractionType.h>

#include <UI/Common/GenericEditProvider.h>
#include <UI/Common/ImageExporter.h>
#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/StickyNote/StickyNoteRemoveCommand.h>
#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <QScrollBar>
#include <QVBoxLayout>
#include <QPrinter>
#include <QPrintDialog>
#include <QApplication>
#include <QGraphicsItem>

// NOTE : Design screen which include schematic's general functions.



namespace AL_UI
{
    //-----
    // Function: DesignWidgetEx::DesignWidgetEx()
    // Changed: 17.12.2026 — Register the graphics viewport as a drop target so
    // library drags reach the diagram after the tab moves to a tear-off window.
    //-----
    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::DesignWidgetEx()
    //-----------------------------------------------------------------------------
    DesignWidgetEx::DesignWidgetEx(AL_KactusAPI::LibraryInterface* designInterface, AL_KactusAPI::LibraryInterface* libraryInterface, QWidget* parent) :
        TabDocument(parent, DOC_ZOOM_SUPPORT | DOC_DRAW_MODE_SUPPORT | DOC_PRINT_SUPPORT | DOC_PROTECTION_SUPPORT |
            DOC_EDIT_SUPPORT | DOC_VISIBILITY_CONTROL_SUPPORT, 30, 300),
        designInterface_(designInterface),
        libraryInterface_(libraryInterface),
        view_(new QGraphicsView(this)),
        editedComponent_(),
        viewName_(),
        editProvider_(new GenericEditProvider(EDIT_HISTORY_SIZE)),
        diagram_(0)
    {
        supportedWindows_ |= TabDocument::VENDOREXTENSIONWINDOW;

        // Changed: 05.10.2026 — Enum name is PROJECT_DESIGN_SCHEMATIC.
        // Changed: 05.10.2026 — Design canvas is a project schematic.
        whatWindowIsThis_ = TabDocument::PROJECT_DESIGN_SCHEMATIC;

        view_->setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
        view_->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        view_->setAlignment(Qt::AlignLeft | Qt::AlignTop);

        // Changed: 17.12.2026 — QGraphicsView::setAcceptDrops does not mark the viewport.
        // A tear-off host stops drag propagation at the top-level window, so the viewport must accept drops.
        view_->setAcceptDrops(true);
        view_->viewport()->setAcceptDrops(true);
        //    view_->setDragMode(QGraphicsView::RubberBandDrag);
        //    view_->setRubberBandSelectionMode(Qt::IntersectsItemShape);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(view_);

        view_->verticalScrollBar()->setTracking(true);
        connect(view_->verticalScrollBar(), SIGNAL(valueChanged(int)), this, SLOT(onVerticalScroll(int)));

        addVisibilityControl(tr("Sticky Notes"), true);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::~DesignWidgetEx()
    //-----------------------------------------------------------------------------
    DesignWidgetEx::~DesignWidgetEx()
    {
        view_->verticalScrollBar()->disconnect(this);

        delete diagram_;
        diagram_ = 0;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getIdentifyingVLNV()
    //-----------------------------------------------------------------------------
    VLNV DesignWidgetEx::getIdentifyingVLNV() const
    {
        const QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf = diagram_->getDesignConfiguration();

        if (designConf)
        {
            return designConf->getDesignRef();
        }
        else
        {
            return editedComponent_->getHierRef(viewName_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setDiagram()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::setDiagram(DesignDiagramEx* diagram)
    {
        diagram_ = diagram;

        // Changed: 12.10.2026 — Open Component is AwmSignal::signalOpenComponent_*, not this relay.
        connect(diagram_, SIGNAL(openDesign(const VLNV&, const QString&)),
            this, SIGNAL(openDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(openSWDesign(const VLNV&, QString const&)),
            this, SIGNAL(openSWDesign(const VLNV&, QString const&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(openBus(VLNV const&)),
            this, SIGNAL(openBus(VLNV const&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(openCSource(ComponentItemEx*)),
            this, SIGNAL(openCSource(ComponentItemEx*)), Qt::UniqueConnection);

        connect(diagram_, SIGNAL(componentSelected(ComponentItemEx*)),
            this, SIGNAL(componentSelected(ComponentItemEx*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(interfaceSelected(ConnectionEndpointEx*)),
            this, SIGNAL(interfaceSelected(ConnectionEndpointEx*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(connectionSelected(GraphicsConnection*)),
            this, SIGNAL(connectionSelected(GraphicsConnection*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(clearItemSelection()),
            this, SIGNAL(clearItemSelection()), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(componentInstantiated(ComponentItemEx*)),
            this, SIGNAL(componentInstantiated(ComponentItemEx*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(componentInstanceRemoved(ComponentItemEx*)),
            this, SIGNAL(componentInstanceRemoved(ComponentItemEx*)), Qt::UniqueConnection);

        connect(diagram_, SIGNAL(inputMessage(const QString&)),
            this, SIGNAL(inputMessage(const QString&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);

        connect(diagram_, SIGNAL(helpUrlRequested(QString const&)),
            this, SIGNAL(helpUrlRequested(QString const&)), Qt::UniqueConnection);

        connect(diagram_, SIGNAL(deleteSelectedItems()), this, SLOT(onDeleteSelectedItems()), Qt::UniqueConnection);

        view_->setScene(diagram_);

        centerViewTo(QPointF(0, 0));
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setZoomLevel()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::setZoomLevel(int level)
    {
        TabDocument::setZoomLevel(level);

        double newScale = getZoomLevel() / 100.0;
        QTransform oldMatrix = view_->transform();
        view_->resetTransform();
        view_->translate(oldMatrix.dx(), oldMatrix.dy());
        view_->scale(newScale, newScale);

        emit zoomChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::fitInView()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::fitInView()
    {
        QRectF itemRect = diagram_->itemsBoundingRect();
        float scaleX = qMax(0, view_->width() - 10 - view_->verticalScrollBar()->width()) / itemRect.width();
        float scaleY = qMax(0, view_->height() - 10 - view_->horizontalScrollBar()->height()) / itemRect.height();

        int scaleLevel = int(qMin(scaleX, scaleY) * 10) * 10;
        setZoomLevel(scaleLevel);

        centerViewTo(itemRect.center());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setMode()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::setMode(DrawMode mode)
    {
        diagram_->setMode(mode);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setProtection()
    //-----------------------------------------------------------------------------
    //void DesignWidgetEx::setProtection(bool locked)
    //{
    //    TabDocument::setProtection(locked);
    //    diagram_->setProtection(locked);
    //    diagram_->setMode(MODE_SELECT);
    //}

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::refresh()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::refresh()
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        AL_KactusAPI::LibraryInterface* libraryInterface = designInterface_;
        VLNV vlnv = editedComponent_->getVlnv();

        if (!libraryInterface->contains(vlnv))
        {
            libraryInterface = libraryInterface_;
        }

        QSharedPointer<AL_IPXACTModels::Component> comp = libraryInterface->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();

        setDesign(comp, viewName_);
        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        TabDocument::refresh();

        QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getOpenDocument()
    //-----------------------------------------------------------------------------
    VLNV DesignWidgetEx::getOpenDocument() const
    {
        if (editedComponent_ != 0)
        {
            return editedComponent_->getVlnv();
        }

        return VLNV();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getDocumentVLNV()
    //-----------------------------------------------------------------------------
    VLNV DesignWidgetEx::getDocumentVLNV() const
    {
        return editedComponent_->getVlnv();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getEditProvider()
    //-----------------------------------------------------------------------------
    QSharedPointer<IEditProvider> DesignWidgetEx::getEditProvider() const
    {
        return editProvider_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::save()
    // Changed: 24.10.2026 — Also write instance components whose bus interface
    // lists changed in this edit. Leave unmodified library components on disk.
    //-----------------------------------------------------------------------------
    bool DesignWidgetEx::save()
    {
        getDiagram()->updateHierComponent();

        // Create the design.
        QSharedPointer<AL_IPXACTModels::Design> design = getDiagram()->getDesign();
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf = getDiagram()->getDesignConfiguration();

        if (design == 0)
        {
            return false;
        }

        designInterface_->beginSave();

        bool writeSucceeded = true;

        // Write the files.
        if (designConf && !designInterface_->writeModelToFile(designConf))
        {
            writeSucceeded = false;
        }

        if (!designInterface_->writeModelToFile(design))
        {
            writeSucceeded = false;
        }

        if (!designInterface_->writeModelToFile(editedComponent_))
        {
            writeSucceeded = false;
        }

        // Changed: 24.10.2026 — Write instance components whose bus interface
        // lists changed. Skip VLNVs that are not in a library, and do not write
        // unchanged components.
        for (QSharedPointer<AL_IPXACTModels::Component> const& instanceComponent :
            getDiagram()->InstanceComponentsWithChangedBusInterfaces())
        {
            if (instanceComponent.isNull() || !instanceComponent->getVlnv().isValid())
            {
                continue;
            }

            // Changed: 24.10.2026 — Design contains() is true for a library VLNV
            // while getPath() is empty. Write the handler that has the file.
            // VLNV used to choose the handler that stores this instance. Added: 24.10.2026
            VLNV const instanceVlnv = instanceComponent->getVlnv();
            AL_KactusAPI::LibraryInterface* handler = nullptr;
            if (designInterface_ != nullptr && !designInterface_->getPath(instanceVlnv).isEmpty())
            {
                handler = designInterface_;
            }
            else if (libraryInterface_ != nullptr && !libraryInterface_->getPath(instanceVlnv).isEmpty())
            {
                handler = libraryInterface_;
            }

            if (handler == nullptr)
            {
                continue;
            }

            if (!handler->writeModelToFile(instanceComponent))
            {
                writeSucceeded = false;
                continue;
            }

            getDiagram()->SetInstanceBusInterfaceSnapshot(instanceComponent);
        }

        designInterface_->endSave();

        if (writeSucceeded)
        {
            return TabDocument::save();
        }
        else
        {
            //        emit errorMessage(tr("Error saving design to disk."));
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::onVerticalScroll()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::onVerticalScroll(int y)
    {
        QPointF pt(0.0, y);
        QTransform mat = view_->transform().inverted();
        diagram_->onVerticalScroll(mat.map(pt).y());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setDesign()
    //-----------------------------------------------------------------------------
    bool DesignWidgetEx::setDesign(QSharedPointer<AL_IPXACTModels::Component> component, const QString& viewName)
    {
        editedComponent_ = component;
        viewName_ = viewName;

        //    test(component, viewName);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::removeSelectedNotes()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::removeSelectedNotes()
    {
        QList<QGraphicsItem*> selectedItems = getDiagram()->selectedItems();
        getDiagram()->clearSelection();

        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
        foreach(QGraphicsItem * selected, selectedItems)
        {
            StickyNote* note = qgraphicsitem_cast<StickyNote*>(selected);
            StickyNoteRemoveCommand* noteRemoveCommand = new StickyNoteRemoveCommand(
                note, getDiagram(), parentCommand.data());

            connect(noteRemoveCommand, SIGNAL(addVendorExtension(QSharedPointer<VendorExtension>)),
                diagram_, SLOT(onVendorExtensionAdded(QSharedPointer<VendorExtension>)), Qt::UniqueConnection);

            connect(noteRemoveCommand, SIGNAL(removeVendorExtension(QSharedPointer<VendorExtension>)),
                diagram_, SLOT(onVendorExtensionRemoved(QSharedPointer<VendorExtension>)), Qt::UniqueConnection);

            noteRemoveCommand->redo();
        }

        getEditProvider()->addCommand(parentCommand);
        finalizeDiagramSelectionAfterDelete();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::removeSelectedAssociations()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::removeSelectedAssociations()
    {
        QList<QGraphicsItem*> selectedItems = getDiagram()->selectedItems();
        getDiagram()->clearSelection();

        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
        foreach(QGraphicsItem * selected, selectedItems)
        {
            Association* association = qgraphicsitem_cast<Association*>(selected);
            QUndoCommand* associationRemoveCmd =
                new AssociationRemoveCommand(association, getDiagram(), parentCommand.data());

            associationRemoveCmd->redo();
        }

        getEditProvider()->addCommand(parentCommand);
        finalizeDiagramSelectionAfterDelete();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getDiagram()
    //-----------------------------------------------------------------------------
    DesignDiagramEx* DesignWidgetEx::getDiagram() const
    {
        return diagram_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::centerViewTo()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::centerViewTo(QPointF const& centerPoint)
    {
        view_->centerOn(centerPoint);
    }



    void DesignWidgetEx::test(QSharedPointer<AL_IPXACTModels::Component> component, const QString& viewName)
    {

        //    QSharedPointer<Component> component = designInterface_->getModel<Component>(componentVLNV);


        //    for (QSharedPointer<BusInterface> const& busInterface : *component->getBusInterfaces())
        //    for (QSharedPointer<BusInterface> bus : *component->getBusInterfaces())
        for (QSharedPointer<AL_IPXACTModels::BusInterface> busIf : *getEditedComponent()->getBusInterfaces())
        {

            //        QString viewName = QString();
            //        if (getActiveView())
            //        {
            //            viewName = getActiveView()->name();
            //        }

            //        QSharedPointer<AbstractionType> absType = busInterface->getAbstractionContainingView(viewName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignWidgetEx::getInterface(const VLNV& vlnv) const
    {
        AL_KactusAPI::LibraryInterface* libraryInterface = getDesignInterface();

        if (!libraryInterface->contains(vlnv))
        {
            libraryInterface = getLibraryInterface();
        }

        return libraryInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getDesignInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignWidgetEx::getDesignInterface() const
    {
        return designInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getLibraryInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignWidgetEx::getLibraryInterface() const
    {
        return libraryInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getOpenViewName()
    //-----------------------------------------------------------------------------
    QString DesignWidgetEx::getOpenViewName() const
    {
        return viewName_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getEditedComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> DesignWidgetEx::getEditedComponent() const
    {
        return editedComponent_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::print()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::print()
    {
        // get the rect that bounds all items on box
        QRectF boundingRect = diagram_->itemsBoundingRect();

        // avoid clipping of the edges of the objects by increasing the rect a little
        boundingRect.setHeight(boundingRect.height() + 2);
        boundingRect.setWidth(boundingRect.width() + 2);

        // set the size of the picture
        QPixmap pic(boundingRect.size().toSize());

        // render the picture for the design
        QPainter picPainter(&pic);
        picPainter.fillRect(pic.rect(), QBrush(Qt::white));
        diagram_->render(&picPainter, pic.rect(), boundingRect.toRect());

        // create the printer instance, set default settings for it and
        // execute print dialog for user to select the printer and desired options
        QPrinter printer(QPrinter::ScreenResolution);
        printer.setPageOrientation(QPageLayout::Landscape);
            printer.setPageSize(QPageSize::A4);       //. 2023-11-11 수정
        //printer.setPageSize(QPagedPaintDevice::A4);
        QPrintDialog dialog(&printer, this);

        if (dialog.exec() == QPrintDialog::Accepted)
        {
            // create painter instance to draw the picture for the printer
            QPainter painter(&printer);
            painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing |
                QPainter::SmoothPixmapTransform, true);

            // scale the picture to match the size of the printer page
            QPixmap scaledPixmap = pic.scaled(printer.pageRect(QPrinter::Point).size().toSize(),
                Qt::KeepAspectRatio, Qt::SmoothTransformation);

            // draw the picture on the printer
            painter.drawPixmap(printer.pageRect(QPrinter::Point).topLeft(), scaledPixmap);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::exportImage()
    //-----------------------------------------------------------------------------
    bool DesignWidgetEx::exportImage()
    {
        VLNV designVLNV = getIdentifyingVLNV();
        QString libraryPath = designInterface_->getDirectoryPath(designVLNV);
        return ImageExporter::exportImage(libraryPath, designVLNV, diagram_, this);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setVisibilityControlState()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::setVisibilityControlState(QString const& name, bool state)
    {
        TabDocument::setVisibilityControlState(name, state);
        diagram_->setVisibilityControlState(name, state);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::getInstances()
    //-----------------------------------------------------------------------------
    QList<ComponentItemEx*> DesignWidgetEx::getInstances() const
    {
        return diagram_->getInstances();
    }

    //-----------------------------------------------------------------------------
    // Function: showEvent()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::showEvent(QShowEvent* event)
    {
        TabDocument::showEvent(event);
        diagram_->onShow();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::setEditedComponent()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::setEditedComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        editedComponent_ = component;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidgetEx::finalizeDiagramSelectionAfterDelete()
    //-----------------------------------------------------------------------------
    void DesignWidgetEx::finalizeDiagramSelectionAfterDelete()
    {
        ComponentDesignDiagramEx* componentDiagram =
            dynamic_cast<ComponentDesignDiagramEx*>(getDiagram());

        if (componentDiagram != 0)
        {
            componentDiagram->commitSelection();
        }
    }
}