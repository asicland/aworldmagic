#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/VlnvFieldSuggestions.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>

namespace
{
    namespace Local
    {
        QStringList UniqueSorted(QStringList const& values)
        {
            QStringList unique;
            for (QString const& value : values)
            {
                QString const trimmed = value.trimmed();
                if (trimmed.isEmpty())
                {
                    continue;
                }
                if (unique.contains(trimmed, Qt::CaseInsensitive))
                {
                    continue;
                }
                unique.append(trimmed);
            }
            unique.sort(Qt::CaseInsensitive);
            return unique;
        }

        bool SameField(QString const& typed, QString const& stored)
        {
            return typed.trimmed().compare(stored.trimmed(), Qt::CaseInsensitive) == 0;
        }
    }
}

//-----
// Function: VlnvFieldSuggestions::VlnvFieldSuggestions()
// Date: 17.12.2026
// No fields are bound until Bind().
//-----
VlnvFieldSuggestions::VlnvFieldSuggestions(QObject* parent)
    : QObject(parent)
    , _Vendor(nullptr)
    , _Library(nullptr)
    , _Name(nullptr)
    , _Version(nullptr)
{
}

//-----
// Function: VlnvFieldSuggestions::SetDocuments()
// Date: 17.12.2026
// Stores the candidate documents and refreshes bound fields.
//-----
void VlnvFieldSuggestions::SetDocuments(QList<VlnvFieldDocument> const& documents)
{
    _Documents = documents;
    Refresh();
}

//-----
// Function: VlnvFieldSuggestions::Bind()
// Date: 17.12.2026
// Enables autocomplete. Library, Name, and Version show the scoped list when
// the current text matches nothing, so a prefilled foreign library still offers
// the selected vendor's libraries.
//-----
void VlnvFieldSuggestions::Bind(
    MetroLineEdit* vendor,
    MetroLineEdit* library,
    MetroLineEdit* name,
    MetroLineEdit* version)
{
    _Vendor = vendor;
    _Library = library;
    _Name = name;
    _Version = version;

    MetroLineEdit* const fields[] = { vendor, library, name, version };
    for (MetroLineEdit* field : fields)
    {
        if (field == nullptr)
        {
            continue;
        }
        field->EnableAutocomplete(true);
    }
    if (library != nullptr)
    {
        library->SetShowDatabaseWhenUnmatched(true);
    }
    if (name != nullptr)
    {
        name->SetShowDatabaseWhenUnmatched(true);
    }
    if (version != nullptr)
    {
        version->SetShowDatabaseWhenUnmatched(true);
    }

    MetroLineEdit* const parents[] = { vendor, library, name };
    for (MetroLineEdit* field : parents)
    {
        if (field == nullptr || field->LineEdit() == nullptr)
        {
            continue;
        }
        connect(
            field->LineEdit(),
            &QLineEdit::textChanged,
            this,
            &VlnvFieldSuggestions::slotRefresh,
            Qt::UniqueConnection);
    }
    Refresh();
}

//-----
// Function: VlnvFieldSuggestions::Refresh()
// Date: 17.12.2026
// Vendor is every document vendor. Each later field requires the parent text
// to match. An empty parent yields an empty child list.
//-----
void VlnvFieldSuggestions::Refresh()
{
    if (_Vendor == nullptr || _Vendor->LineEdit() == nullptr)
    {
        return;
    }

    QString const vendor = _Vendor->LineEdit()->text();
    QString const library = (_Library != nullptr && _Library->LineEdit() != nullptr)
        ? _Library->LineEdit()->text()
        : QString();
    QString const name = (_Name != nullptr && _Name->LineEdit() != nullptr)
        ? _Name->LineEdit()->text()
        : QString();

    QStringList vendors;
    QStringList libraries;
    QStringList names;
    QStringList versions;
    bool const vendorReady = !vendor.trimmed().isEmpty();
    bool const libraryReady = vendorReady && !library.trimmed().isEmpty();
    bool const nameReady = libraryReady && !name.trimmed().isEmpty();

    for (VlnvFieldDocument const& document : _Documents)
    {
        vendors.append(document._Vendor);
        if (!vendorReady || !Local::SameField(vendor, document._Vendor))
        {
            continue;
        }
        libraries.append(document._Library);
        if (!libraryReady || !Local::SameField(library, document._Library))
        {
            continue;
        }
        names.append(document._Name);
        if (!nameReady || !Local::SameField(name, document._Name))
        {
            continue;
        }
        versions.append(document._Version);
    }

    _Vendor->SetSuggestionDatabase(Local::UniqueSorted(vendors));
    if (_Library != nullptr)
    {
        _Library->SetSuggestionDatabase(Local::UniqueSorted(libraries));
    }
    if (_Name != nullptr)
    {
        _Name->SetSuggestionDatabase(Local::UniqueSorted(names));
    }
    if (_Version != nullptr)
    {
        _Version->SetSuggestionDatabase(Local::UniqueSorted(versions));
    }
}

//-----
// Function: VlnvFieldSuggestions::slotRefresh()
// Date: 17.12.2026
// Parent field text changed.
//-----
void VlnvFieldSuggestions::slotRefresh()
{
    Refresh();
}
