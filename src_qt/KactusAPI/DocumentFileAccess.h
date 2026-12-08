//-----------------------------------------------------------------------------
// File: DocumentFileAccess.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 09.02.2018
//
// Description:
// Reading and writing of IP-XACT documents using a standard file system.
//-----------------------------------------------------------------------------

#pragma once

#include <KactusAPI/BuildOptionsH.h>


//-----------------------------------------------------------------------------
//! Reading and writing of IP-XACT documents using a standard file system.
//-----------------------------------------------------------------------------
namespace DocumentFileAccess 
{
    //! Reads the document from given path.
//    KACTUS2_API QSharedPointer<AL_IPXACTModels::Document> readDocument(QString const& path);
    AL_KactusAPI_EXPORT QSharedPointer<AL_IPXACTModels::Document> readDocument(QString const& path);

    //! Writes to document model to the given path.
//    KACTUS2_API bool writeDocument(QSharedPointer<AL_IPXACTModels::Document> model, QString const& path);
    AL_KactusAPI_EXPORT bool writeDocument(QSharedPointer<AL_IPXACTModels::Document> model, QString const& path);

};

