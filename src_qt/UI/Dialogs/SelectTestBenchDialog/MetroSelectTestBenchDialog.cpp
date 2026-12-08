#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroCheckableListDialog.h>

#include "MetroSelectTestBenchDialog.h"

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::CardTitle()
        // Date: 20.11.2026
        // Empty title becomes the default Select TestBench caption.
        //-----
        QString CardTitle(QString const& title)
        {
            const QString trimmed = title.trimmed();
            if (trimmed.isEmpty())
            {
                return QStringLiteral("Select TestBench");
            }
            return trimmed;
        }
    }
}

namespace AL_UI2
{

    //-----
    // Function: MetroSelectTestBenchDialog::Exec()
    // Date: 20.11.2026
    // Opens the Metro check list. An empty title is Select TestBench.
    //-----
    bool MetroSelectTestBenchDialog::Exec(
        QWidget* owner,
        QStringList const& testBenchNames,
        QStringList* selectedNames,
        QString const& title)
    {
        return MetroCheckableListDialog::Exec(
            owner,
            Local::CardTitle(title),
            testBenchNames,
            selectedNames);
    }

}
