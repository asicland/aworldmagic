#pragma once

#include <AL_Theme/Widgets/VlnvFieldSuggestions.h>
#include <AL_Comm/VLNV.h>

/*!
 * Copy every VLNV into field records. Document type is not filtered.
 * Changed: 17.12.2026 — Drop the IP-XACT type argument so every document in the
 * handler list can supply Vendor, Library, Name, and Version.
 * Added: 17.12.2026
 *
 * Header-only so AL_Theme does not link VLNV. Callers already include AL_Comm.
 *
 * @param [in] documents Library or design VLNVs.
 * @return Field records in input order.
 */
inline QList<VlnvFieldDocument> VlnvFieldDocuments(QList<VLNV> const& documents)
{
    QList<VlnvFieldDocument> fields;
    for (VLNV const& vlnv : documents)
    {
        VlnvFieldDocument field;
        field._Vendor = vlnv.getVendor();
        field._Library = vlnv.getLibrary();
        field._Name = vlnv.getName();
        field._Version = vlnv.getVersion();
        fields.append(field);
    }
    return fields;
}
