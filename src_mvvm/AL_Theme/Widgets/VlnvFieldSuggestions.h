#pragma once

#include <AL_Theme/BuildOptionsH.h>

class MetroLineEdit;

/*!
 * One IP-XACT document reduced to the four VLNV field strings.
 * Added: 17.12.2026
 *
 * AL_Theme does not include VLNV. Callers copy vendor, library, name, and
 * version into this record. VlnvFieldSuggestionsOfType.h does that for VLNV.
 */
struct AL_THEME_EXPORT VlnvFieldDocument
{
    //! Vendor field. Added: 17.12.2026
    QString _Vendor;
    //! Library field. Added: 17.12.2026
    QString _Library;
    //! Name field. Added: 17.12.2026
    QString _Name;
    //! Version field. Added: 17.12.2026
    QString _Version;
};

/*!
 * Cascading Vendor, Library, Name, and Version autocomplete for one document list.
 * Added: 17.12.2026
 *
 * Library candidates are the libraries of documents whose vendor matches the
 * Vendor field. Name and Version narrow the same way. An empty parent field
 * leaves the child lists empty. The text already in a field is not cleared.
 */
class AL_THEME_EXPORT VlnvFieldSuggestions : public QObject
{
    Q_OBJECT

public:
    /*!
     * Own the suggestion refresher.
     * Added: 17.12.2026
     *
     * @param [in] parent Owner. Dialog host widgets keep the refresher alive.
     */
    explicit VlnvFieldSuggestions(QObject* parent = nullptr);

    /*!
     * Replace the document list and refresh bound fields.
     * Added: 17.12.2026
     *
     * @param [in] documents Field records for one IP-XACT type.
     */
    void SetDocuments(QList<VlnvFieldDocument> const& documents);

    /*!
     * Attach editable VLNV fields and enable autocomplete.
     * Added: 17.12.2026
     *
     * Library, Name, and Version show their scoped list when the current text
     * matches nothing. Vendor keeps prefix matching. version may be null.
     *
     * @param [in] vendor Vendor field.
     * @param [in] library Library field.
     * @param [in] name Name field.
     * @param [in] version Version field, or null when the form has no version.
     */
    void Bind(
        MetroLineEdit* vendor,
        MetroLineEdit* library,
        MetroLineEdit* name,
        MetroLineEdit* version);

private:
    void Refresh();

    //! Documents that supply candidates. Added: 17.12.2026
    QList<VlnvFieldDocument> _Documents;
    //! Bound vendor field. Added: 17.12.2026
    MetroLineEdit* _Vendor;
    //! Bound library field. Added: 17.12.2026
    MetroLineEdit* _Library;
    //! Bound name field. Added: 17.12.2026
    MetroLineEdit* _Name;
    //! Bound version field. Added: 17.12.2026
    MetroLineEdit* _Version;

private slots:
    //! Rebuild child candidate lists after a parent field changes. Added: 17.12.2026
    void slotRefresh();
};
