#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: DesignWidget.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 12.6.2012
//
// Description:
// Base class for all design widgets.
//-----------------------------------------------------------------------------

#include "DesignWidget.h"









#include <UI/Common/GenericEditProvider.h>
#include <UI/Common/ImageExporter.h>
#include <UI/Common/DesignDiagram.h>
#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/StickyNote/StickyNoteRemoveCommand.h>
#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>


namespace AL_UI
{

    // NOTE : Design screen which include schematic's general functions.

    //-----
    // Function: DesignWidget::DesignWidget()
    // Changed: 17.12.2026 — Register the graphics viewport as a drop target so
    // library drags reach the diagram after the tab moves to a tear-off window.
    //-----
    //-----------------------------------------------------------------------------
    // Function: DesignWidget::DesignWidget()
    //-----------------------------------------------------------------------------
    DesignWidget::DesignWidget(AL_KactusAPI::LibraryInterface* designInterface, AL_KactusAPI::LibraryInterface* libraryInterface, QWidget* parent):
        TabDocument(parent, DOC_ZOOM_SUPPORT | DOC_DRAW_MODE_SUPPORT | DOC_PRINT_SUPPORT | DOC_PROTECTION_SUPPORT |
                    DOC_EDIT_SUPPORT | DOC_VISIBILITY_CONTROL_SUPPORT, 30, 300),
        designInterface_(designInterface),
        libraryInterface_(libraryInterface),
        view_(new QGraphicsView(this)),
        editedComponent_(),
        viewName_(),
        editProvider_(new GenericEditProvider(EDIT_HISTORY_SIZE)),
#ifdef __AL_AWM_MODIFY__
        diagram_(nullptr)
#else
        diagram_(0)
#endif
    {
        supportedWindows_ |= TabDocument::VENDOREXTENSIONWINDOW;

        // Changed: 05.10.2026 — Design canvas is a project schematic.
        whatWindowIsThis_ = TabDocument::PROJECT_DESIGN_SCHEMATIC;

        view_->setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
        view_->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        view_->setAlignment(Qt::AlignLeft | Qt::AlignTop);

        // Changed: 17.12.2026 — QGraphicsView::setAcceptDrops does not mark the viewport.
        // A tear-off host stops drag propagation at the top-level window, so the viewport must accept drops.
        view_->setAcceptDrops(true);
        view_->viewport()->setAcceptDrops(true);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(view_);

        view_->verticalScrollBar()->setTracking(true);
        connect(view_->verticalScrollBar(), SIGNAL(valueChanged(int)), this, SLOT(onVerticalScroll(int)));

	    addVisibilityControl(tr("Sticky Notes"), true);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::~DesignWidget()
    //-----------------------------------------------------------------------------
    DesignWidget::~DesignWidget()
    {
        view_->verticalScrollBar()->disconnect(this);

#ifdef __AL_AWM_MODIFY__
        if (diagram_ != nullptr) {
            delete diagram_;
            diagram_ = nullptr;
        }
#else
        delete diagram_;
        diagram_ = 0;
#endif
        
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getIdentifyingVLNV()
    //-----------------------------------------------------------------------------
    VLNV DesignWidget::getIdentifyingVLNV() const 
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

    //-----
    // Function: DesignWidget::DocumentXmlPath()
    // Date: 19.10.2026
    // Design XML of the identifying VLNV for the tab clipboard menu.
    //-----
    QString DesignWidget::DocumentXmlPath() const
    {
        AL_KactusAPI::LibraryInterface* const designInterface = getDesignInterface();
        if (designInterface == nullptr || diagram_ == nullptr)
        {
            return QString();
        }

        // designConf absent still needs the edited component. Added: 19.10.2026
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> const designConf = diagram_->getDesignConfiguration();
        if (!designConf && editedComponent_.isNull())
        {
            return QString();
        }

        VLNV const vlnv = getIdentifyingVLNV();
        if (!vlnv.isValid())
        {
            return QString();
        }

        return designInterface->getPath(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setDiagram()
    //-----------------------------------------------------------------------------
    void DesignWidget::setDiagram(DesignDiagram* diagram)
    {
        diagram_ = diagram;

        // Changed: 12.10.2026 — Open Component is AwmSignal::signalOpenComponent_*, not this relay.
        connect(diagram_, SIGNAL(openDesign(const VLNV&, const QString&)),
            this, SIGNAL(openDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(openSWDesign(const VLNV&, QString const&)),
            this, SIGNAL(openSWDesign(const VLNV&, QString const&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(openBus(VLNV const&)),
            this, SIGNAL(openBus(VLNV const&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(openCSource(ComponentItem*)),
            this, SIGNAL(openCSource(ComponentItem*)), Qt::UniqueConnection);

        connect(diagram_, SIGNAL(componentSelected(ComponentItem*)),
            this, SIGNAL(componentSelected(ComponentItem*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(interfaceSelected(ConnectionEndpoint*)),
            this, SIGNAL(interfaceSelected(ConnectionEndpoint*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(connectionSelected(GraphicsConnection*)),
            this, SIGNAL(connectionSelected(GraphicsConnection*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(clearItemSelection()),
            this, SIGNAL(clearItemSelection()), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(componentInstantiated(ComponentItem*)),
            this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(componentInstanceRemoved(ComponentItem*)),
            this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

        connect(diagram_, SIGNAL(inputMessage(const QString&)),
            this, SIGNAL(inputMessage(const QString&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        connect(diagram_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        
        connect(diagram_, SIGNAL(deleteSelectedItems()), this, SLOT(onDeleteSelectedItems()), Qt::UniqueConnection);

        view_->setScene(diagram_);
        centerViewTo(QPointF(0, 0));
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setZoomLevel()
    //-----------------------------------------------------------------------------
    void DesignWidget::setZoomLevel(int level)
    {
        TabDocument::setZoomLevel(level);

        double newScale = getZoomLevel() / 100.0;
        QTransform oldMatrix = view_->transform();
        view_->resetTransform();
        view_->translate(oldMatrix.dx(), oldMatrix.dy());
        view_->scale(newScale, newScale);

        emit AwmSignal::GetInst()->signalDesignWidgetZoomChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::fitInView()
    //-----------------------------------------------------------------------------
    void DesignWidget::fitInView()
    {
        QRectF itemRect = diagram_->itemsBoundingRect();
        float scaleX = qMax(0, view_->width() - 10 - view_->verticalScrollBar()->width()) / itemRect.width();
        float scaleY = qMax(0, view_->height() - 10 - view_->horizontalScrollBar()->height()) / itemRect.height();

        int scaleLevel = int(qMin(scaleX, scaleY) * 10) * 10;
        setZoomLevel(scaleLevel);

        centerViewTo(itemRect.center());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setMode()
    // Changed: 04.11.2026 — Cursor follows this design widget. Select uses the
    // arrow; other draw modes use the cross. Tear-off hosts no longer inherit
    // the primary board cursor.
    //-----------------------------------------------------------------------------
    void DesignWidget::setMode(EDrawMode mode)
    {
        diagram_->setMode(mode);

        // Changed: 04.11.2026 — Apply the cursor here. The mode-changed slot used
        // to paint the primary board after the diagram signal fired.
        if (mode == EDrawMode::MODE_SELECT)
        {
            setCursor(Qt::ArrowCursor);
        }
        else
        {
            setCursor(Qt::CrossCursor);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setProtection()
    //-----------------------------------------------------------------------------
    void DesignWidget::setProtection(bool locked)
    {
        TabDocument::setProtection(locked);
        diagram_->setProtection(locked);
        diagram_->setMode(EDrawMode::MODE_SELECT);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::refresh()
    //-----------------------------------------------------------------------------
    void DesignWidget::refresh()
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
    // Function: DesignWidget::getOpenDocument()
    //-----------------------------------------------------------------------------
    VLNV DesignWidget::getOpenDocument() const
    {
        if (editedComponent_ != 0)
        {
            return editedComponent_->getVlnv();
        }

        return VLNV();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getDocumentVLNV()
    //-----------------------------------------------------------------------------
    VLNV DesignWidget::getDocumentVLNV() const
    {
        return editedComponent_->getVlnv();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getEditProvider()
    //-----------------------------------------------------------------------------
    QSharedPointer<IEditProvider> DesignWidget::getEditProvider() const
    {
        return editProvider_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::save()
    //-----------------------------------------------------------------------------
    bool DesignWidget::save()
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
    // Function: DesignWidget::onVerticalScroll()
    //-----------------------------------------------------------------------------
    void DesignWidget::onVerticalScroll(int y)
    {
        QPointF pt(0.0, y);
        QTransform mat = view_->transform().inverted();
        diagram_->onVerticalScroll(mat.map(pt).y());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setDesign()
    //-----------------------------------------------------------------------------
    bool DesignWidget::setDesign(QSharedPointer<AL_IPXACTModels::Component> component, const QString& viewName)
    {
        editedComponent_ = component;
        viewName_ = viewName;

    //    test(component, viewName);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::removeSelectedNotes()
    //-----------------------------------------------------------------------------
    void DesignWidget::removeSelectedNotes()
    {
        QList<QGraphicsItem*> selectedItems = getDiagram()->selectedItems();
        getDiagram()->clearSelection();

        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
        foreach (QGraphicsItem* selected, selectedItems)
        {
            StickyNote* note = qgraphicsitem_cast<StickyNote*>(selected);
            StickyNoteRemoveCommand* noteRemoveCommand = new StickyNoteRemoveCommand(note, getDiagram(), 
                parentCommand.data());

            connect(noteRemoveCommand, SIGNAL(addVendorExtension(QSharedPointer<AL_IPXACTModels::VendorExtension>)),
                diagram_, SLOT(onVendorExtensionAdded(QSharedPointer<AL_IPXACTModels::VendorExtension>)), Qt::UniqueConnection);

            connect(noteRemoveCommand, SIGNAL(removeVendorExtension(QSharedPointer<AL_IPXACTModels::VendorExtension>)),
                diagram_, SLOT(onVendorExtensionRemoved(QSharedPointer<AL_IPXACTModels::VendorExtension>)), Qt::UniqueConnection);

            noteRemoveCommand->redo();
        }

        getEditProvider()->addCommand(parentCommand);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::removeSelectedAssociations()
    //-----------------------------------------------------------------------------
    void DesignWidget::removeSelectedAssociations()
    {
        QList<QGraphicsItem*> selectedItems = getDiagram()->selectedItems();
        getDiagram()->clearSelection();

        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
        foreach (QGraphicsItem* selected, selectedItems)
        {
            Association* association = qgraphicsitem_cast<Association*>(selected);
            QUndoCommand* associationRemoveCmd = new AssociationRemoveCommand(association, getDiagram(), 
                parentCommand.data()); 
            associationRemoveCmd->redo();
        }

        getEditProvider()->addCommand(parentCommand);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getDiagram()
    //-----------------------------------------------------------------------------
    DesignDiagram* DesignWidget::getDiagram() const
    {
        return diagram_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::centerViewTo()
    //-----------------------------------------------------------------------------
    void DesignWidget::centerViewTo(QPointF const& centerPoint)
    {
        view_->centerOn(centerPoint);
    }


    void DesignWidget::test(QSharedPointer<AL_IPXACTModels::Component> component, const QString& viewName)
    {

    //    QSharedPointer<AL_IPXACTModels::Component> component = designInterface_->getModel<AL_IPXACTModels::Component>(componentVLNV);


    //    for (QSharedPointer<AL_IPXACTModels::BusInterface> const& busInterface : *component->getBusInterfaces())
    //    for (QSharedPointer<AL_IPXACTModels::BusInterface> bus : *component->getBusInterfaces())
        for (QSharedPointer<AL_IPXACTModels::BusInterface> busIf : *getEditedComponent()->getBusInterfaces())
        {

    //        QString viewName = QString();
    //        if (getActiveView())
    //        {
    //            viewName = getActiveView()->name();
    //        }

    //        QSharedPointer<AL_IPXACTModels::AbstractionType> absType = busInterface->getAbstractionContainingView(viewName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignWidget::getInterface(const VLNV& vlnv) const
    {
        AL_KactusAPI::LibraryInterface* libraryInterface = getDesignInterface();

        if (!libraryInterface->contains(vlnv))
        {
            libraryInterface = getLibraryInterface();
        }

        return libraryInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getDesignInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignWidget::getDesignInterface() const
    {
        return designInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getLibraryInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignWidget::getLibraryInterface() const
    {
        return libraryInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getOpenViewName()
    //-----------------------------------------------------------------------------
    QString DesignWidget::getOpenViewName() const
    {
        return viewName_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getEditedComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> DesignWidget::getEditedComponent() const
    {
        return editedComponent_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::print()
    //-----------------------------------------------------------------------------
    void DesignWidget::print()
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
    #if (QT_VERSION >= QT_VERSION_CHECK(6, 8, 0))
        printer.setPageSize(QPageSize::A4);       //. 2023-11-11 수정
    #else
        printer.setPageSize(QPagedPaintDevice::A4);
    #endif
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
    // Function: DesignWidget::exportImage()
    //-----------------------------------------------------------------------------
    bool DesignWidget::exportImage()
    {
        VLNV designVLNV = getIdentifyingVLNV();
        QString libraryPath = designInterface_->getDirectoryPath(designVLNV);
        return ImageExporter::exportImage(libraryPath, designVLNV, diagram_, this);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setVisibilityControlState()
    //-----------------------------------------------------------------------------
    void DesignWidget::setVisibilityControlState(QString const& name, bool state)
    {
        TabDocument::setVisibilityControlState(name, state);
        diagram_->setVisibilityControlState(name, state);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::getInstances()
    //-----------------------------------------------------------------------------
    QList<ComponentItem*> DesignWidget::getInstances() const
    {
        return diagram_->getInstances();
    }

    //-----------------------------------------------------------------------------
    // Function: showEvent()
    //-----------------------------------------------------------------------------
    void DesignWidget::showEvent(QShowEvent* event)
    {
        TabDocument::showEvent(event);
        if (diagram_ != nullptr)
        {
            diagram_->onShow();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignWidget::setEditedComponent()
    //-----------------------------------------------------------------------------
    void DesignWidget::setEditedComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        editedComponent_ = component;
    }

}; // end of 'namespace AL_UI'