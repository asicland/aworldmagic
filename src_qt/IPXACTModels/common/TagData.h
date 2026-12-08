//-----------------------------------------------------------------------------
// File: TagData.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 29.08.2019
//
// Description:
// Struct for tag information.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Struct for tag information.
//-----------------------------------------------------------------------------
struct TagData
{
    //! Tag name.
    QString name_;

    //! Tag color in hex code ("#RRGGBB").
    QString color_;

    /*
     *  Comparison operator for tag data.
     */
    bool operator==(TagData const& other) const
    {
        return name_ == other.name_ && color_ == other.color_;
    };

}; // struct TagData

} // namespace AL_IPXACTModels

