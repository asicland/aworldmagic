#pragma once





#include <UI/Dialogs/ObjectSelectionDialog/ObjectSelectionDialog.h>


//#include <UI/Dialogs/ObjectSelectionDialog/ObjectSelectionDialog.h>
namespace AL_UI
{

    namespace LibraryItemSelectionFactory
    {
        /*!
         *  Construct the items for the selection dialog.
         *
         *      @param [in] dialog    The selection dialog.
         *      @param [in] vlvns     List of selectable VLNVs.
         */
       AL_UI_EXPORT void constructItemsForSelectionDialog(AL_KactusAPI::LibraryInterface* library, ObjectSelectionDialog* dialog,
                                             QList<VLNV> const& vlvns);

       namespace Details
       {
            void addComponentFilesAndDesignItems(AL_KactusAPI::LibraryInterface *library, ObjectSelectionDialog* dialog,
                VLNV const& componentVLNV);

            void addDesignItemForConfiguration(AL_KactusAPI::LibraryInterface* library, ObjectSelectionDialog* dialog,
                VLNV const& configurationVLNV);

            void addAbstractionDefinitionItems(AL_KactusAPI::LibraryInterface* library, ObjectSelectionDialog* dialog,
                VLNV const& busDefinitionVLNV);

            void addBusDefintionItemIfOnlyAbstraction(AL_KactusAPI::LibraryInterface* library, ObjectSelectionDialog* dialog,
                VLNV const& abstractionVLNV);
       }
    }

}; // end of 'namespace AL_UI'

