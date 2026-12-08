#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/GlobalLibrary.h>
#include <AL_Behavior/IPXact/ComponentExcelExporter.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        GlobalLibrary::GlobalLibrary(QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler)
            : _libraryHandler(libraryHandler)
        {
        }

        QSharedPointer<AL_IPXACTModels::Component> GlobalLibrary::GetComponent(const VLNV& compVlnv)
        {
            if (!_libraryHandler || !compVlnv.isValid() || !_libraryHandler->contains(compVlnv)) {
                return QSharedPointer<AL_IPXACTModels::Component>();
            }
            return _libraryHandler->getModel(compVlnv).dynamicCast<AL_IPXACTModels::Component>();
        }

        QString GlobalLibrary::GetAbsolutPath(const VLNV& compVlnv)
        {
            QString xmlPath = _libraryHandler->getPath(compVlnv);
            QFileInfo fileInfo(xmlPath);
            QString directory = fileInfo.absolutePath();
            return directory;
        }

        //-----
        // Function: GlobalLibrary::ExportComponentToExcel()
        // Date: 09.09.2026
        // Resolve component + default Export.xlsx path, then write via ComponentExcelExporter.
        //-----
        AL_Interface::ComponentExcelExportResult GlobalLibrary::ExportComponentToExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::ComponentExcelExportResult result;

            QSharedPointer<AL_IPXACTModels::Component> component = GetComponent(componentVlnv);
            if (!component)
            {
                result.errorMessage = QStringLiteral("Component not found in Global Library: %1")
                    .arg(componentVlnv.toString());
                return result;
            }

            QString path = outputPath;
            if (path.isEmpty())
            {
                QString const directory = GetAbsolutPath(componentVlnv);
                if (directory.isEmpty())
                {
                    result.errorMessage = QStringLiteral("Component directory is empty for VLNV: %1")
                        .arg(componentVlnv.toString());
                    return result;
                }
                path = QDir(directory).filePath(QStringLiteral("Export.xlsx"));
            }

            return ComponentExcelExporter::Export(component, path, progress);
        }

        //-----
        // Function: GlobalLibrary::ImportComponentFromExcel()
        // Date: 09.09.2026
        // Resolve component + Export.xlsx, import via ComponentExcelExporter, then save.
        //-----
        AL_Interface::ComponentExcelImportResult GlobalLibrary::ImportComponentFromExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress)
        {
            AL_Interface::ComponentExcelImportResult result;

            QSharedPointer<AL_IPXACTModels::Component> component = GetComponent(componentVlnv);
            if (!component)
            {
                result.errorMessage = QStringLiteral("Component not found in Global Library: %1")
                    .arg(componentVlnv.toString());
                return result;
            }

            QString path = outputPath;
            if (path.isEmpty())
            {
                QString const directory = GetAbsolutPath(componentVlnv);
                if (directory.isEmpty())
                {
                    result.errorMessage = QStringLiteral("Component directory is empty for VLNV: %1")
                        .arg(componentVlnv.toString());
                    return result;
                }
                path = QDir(directory).filePath(QStringLiteral("Export.xlsx"));
            }

            result = ComponentExcelExporter::Import(component, path, progress);
            if (!result.success)
            {
                return result;
            }

            if (!_libraryHandler || !_libraryHandler->writeModelToFile(component))
            {
                result.success = false;
                result.errorMessage = QStringLiteral("Failed to save component after import: %1")
                    .arg(componentVlnv.toString());
                return result;
            }

            return result;
        }
    
    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
