//-----------------------------------------------------------------------------
// File: HWDesignWidgetEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:
// Date:
//
// Description:
// HWDesignWidgetEx is used to edit and view one design
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/DesignWidgetEx.h>

#include <QString>
#include <QKeyEvent>
#include <QSharedPointer>



class ActiveBusInterfaceItem;
class Component;
class DesignConfiguration;
class ExpressionParser;
class LibraryInterface;
class ListParameterFinder;
class MultipleParameterFinder;
class VLNV;



namespace AL_UI
{
    class HWComponentItemEx;

    //-----------------------------------------------------------------------------
    //! HWDesignWidgetEx is used to edit and view one design
    //-----------------------------------------------------------------------------
    class HWDesignWidgetEx : public DesignWidgetEx
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] lh                                  The library interface.
         *      @param [in] designAndInstancesParameterFinder   Parameter finder for design parameter reference tree.
         *      @param [in] designParameterFinder               Design parameter finder.
         *      @param [in] parent                              Owner of this object.
         */
        HWDesignWidgetEx(AL_KactusAPI::LibraryInterface* designInterface,
            AL_KactusAPI::LibraryInterface* libraryInterface,
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndIsntancesParameterFinder,
            QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder, QWidget* parent = 0);

        /*!
         *  The destructor.
         */
        virtual ~HWDesignWidgetEx();

        /*!
         *  Set the design to be displayed in the block diagram
         *
         *      @param [in] vlnv        VLNV of the design to open
         *      @param [in] viewName    Name of the view to open within component.
         */
        virtual bool setDesign(VLNV const& vlnv, QString const& viewName);

        /*!
         *  Returns the supported draw modes.
         */
        virtual unsigned int getSupportedDrawModes() const;

        /*!
         *  Returns the implementation attribute.
         */
        virtual AL_IPXACTModels::KactusAttribute::Implementation getImplementation() const;

    signals:

        /*!
         *  Emitted when user wants to refresh this widget
         *
             *      @param [in] designWidget    Pointer to this HWDesignWidgetEx instance
         */
        void refresh(const HWDesignWidgetEx* designWidget);

    public slots:

        //! Saves the design as new object.
        virtual bool saveAs();

        /*!
         *  Handler for item deletion in the design diagram.
         */
        virtual void onDeleteSelectedItems();

    protected:

        /*!
         *  Handler for key press event.
         *
         *      @param [in] event   The selected key event.
         */
        void keyPressEvent(QKeyEvent* event);

    private:

        //! No mutants allowed.
        HWDesignWidgetEx(const HWDesignWidgetEx&);
        HWDesignWidgetEx& operator=(const HWDesignWidgetEx&);

        /*!
         *  Delete the selected component items.
         *
         *      @param [in] selectedItems   The selected graphics items.
         */
        void deleteSelectedComponentItems(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Delete the selected bus interface items.
         *
         *      @param [in] selectedItems   The selected graphics items.
         */
        void deleteSelectedBusInterfaceItems(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Delete the selected bus port items.
         *
         *      @param [in] selectedItems   The selected graphics items.
         */
        void deleteSelectedBusPortItems(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Delete the selected HW connection items.
         *
         *      @param [in] selectedItems   The selected graphics items.
         */
        void deleteSelectedHWConnectionItems(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Delete the selected ad hoc connection items.
         *
         *      @param [in] selectedItems   The selected graphics items.
         */
        void deleteSelectedAdHocConnectionItems(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Delete the selected ad hoc interface items. Only invalid interfaces can be deleted.
         *
         *      @param [in] selectedItems   A list of the selected items.
         */
        void deleteSelectedAdhocInterfaces(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Delete the selected ad hoc port items. Only invalid ports can be deleted.
         *
         *      @param [in] selectedItems   A list of the selected items.
         */
        void deleteSelectedAdHocPorts(QList<QGraphicsItem*> selectedItems);

        /*!
         *  Create an empty hierarchical component.
         *
         *      @return Pointer to the created component.
         */
        QSharedPointer<AL_IPXACTModels::Component> createEmptyDesign(VLNV const& prevlnv);

        /*!
         *  Set a design to be edited.
         *
         *      @param [in] comp        The selected component.
         *      @param [in] viewName    The name of the view containing the design.
         *
         *      @return True, if the design is set correctly, false if an error occurred.
         */
        bool setDesign(QSharedPointer<AL_IPXACTModels::Component> comp, const QString& viewName);

        /*!
         *  Create an empty design and configuration for a component.
         *
         *      @param [in] component   Pointer to the component to create the design for.
         *      @param [in] dirPath     File path to the directory to create the design and configuration to.
         */
        void createDesignForComponent(QSharedPointer<AL_IPXACTModels::Component> component, const QString& dirPath);

        /*!
         *  Update the files.
         *
         *      @param [in] topComponent        The top component of the design.
         *      @param [in] sourcePath          The source path.
         *      @param [in] targetPath          The target directory.
         */
        void updateFiles(QSharedPointer<AL_IPXACTModels::Component> topComponent, QString const& sourcePath,
            QString const& targetPath) const;

        void finalizeDiagramSelectionAfterDelete();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The expression parser for the top component.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! Design interface.
        AL_KactusAPI::LibraryInterface* designInterface_;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libraryInterface_;
    };
}



