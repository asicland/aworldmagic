//-----------------------------------------------------------------------------
// File: LibraryUtils.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 22.6.2011
//
// Description:
// Library utility functions.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>





namespace AL_UI
{

//-----------------------------------------------------------------------------

/*!
 *  Creates a flattened system design based on the given component. This function
 *  searches for programmable elements, creates corresponding SW components and
 *  generates a system design.
 *
 *      @param [in]  lh         The library interface.
 *      @param [in]  component  The component.
 *      @param [out] sysDesign  The resulted system design.
 */
void generateSystemDesignV2(AL_KactusAPI::LibraryInterface* lh, VLNV const& designVLNV, AL_IPXACTModels::Design& sysDesign);

/*!
 *  Updates the system design based on the given component. This function reflects
 *  the changes in the HW component and its software mappings to the given system design.
 *
 *      @param [in]    lh         The library interface.
 *      @param [in,out] sysDesign  The system design to update.
 */
void updateSystemDesignV2(AL_KactusAPI::LibraryInterface* lh, VLNV const& designVLNV, AL_IPXACTModels::Design& sysDesign,
                          QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf);

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

