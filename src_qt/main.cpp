#include <Global/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/AwmSignal.h>

#include <IPXACTModels/Header.h>
#include <KactusAPI/Header.h>
#include <AWorldMagicAPI/Header.h>



#include <UI/Settings/SettingsUpdater.h>
#include <AL_Factory/Model.h>
#include <AL_Factory/Singleton.h>

#include <AL_MainWindow/MainWindow.h>
#include <AL_Theme/AwmThemeManager.h>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    // Changed: 31.08.2026 — Create AwmProperties before Theme Load/Save so QSettings
    // uses the same IniFormat + {AwmDataRoot}/ini path on Windows and Linux.
    // Loading Theme before CreateInst() used NativeFormat (~/.config on Linux),
    // while Accent menu SaveSettings wrote to the app ini — so Linux never restored Accent.
    AL_Factory::Singletone::Create(&a);

    // Changed: 22.12.2026 — Leave the ClickOnce Apps\2.0 cwd when the data root exists
    // so file dialogs do not default to the launcher cache folder.
    QString const awmDataRootPath = AwmConst::Inst()->GetAwmDataRootPath();
    if (!awmDataRootPath.isEmpty() && QDir(awmDataRootPath).exists())
    {
        QDir::setCurrent(awmDataRootPath);
    }

    // Changed: 31.08.2026 — Load Theme/Accent from QSettings (default Accent=Purple, Theme=Light).
    AwmThemeManager::Inst()->LoadSettings();
    AwmThemeManager::Inst()->Apply(&a);

    // Changed: 31.08.2026 — Persist Theme/Accent on exit (same QSettings path as Load).
    QObject::connect(&a, &QCoreApplication::aboutToQuit, []() {
        AwmThemeManager::Inst()->SaveSettings();
    });

    QSharedPointer<AL_Interface::ModelMain> modelMain = AL_Factory::Model::Main();

#if (QT_VERSION >= QT_VERSION_CHECK(6, 2, 4))
    qInfo() << "Qt Version: 6.2.4, OS maybe win";
#elif (QT_VERSION == QT_VERSION_CHECK(5,9,7))
    qInfo() << "Qt Version: 5.9.7, OS maybe CentOS7";
#else
    qInfo() << "Qt Version:" << QT_VERSION_STR;
#endif

    qInfo() << "AWorldMagic_Ini_Path:" << AwmConst::Inst()->GetAwmDataRootPath_ini();
    qInfo() << "AWorldMagic_Organization_Name:" << AwmConst::Inst()->GetOrganizationName();
    qInfo() << "AWorldMagic_BaseLayOut_Name:" << AwmConst::Inst()->GetBaseLayOutName();
    qInfo() << "AWorldMagic App Execute Path:" << QCoreApplication::applicationDirPath();

    //QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, AwmProperties::Inst()->getIniPath());
    //QSettings::setDefaultFormat(QSettings::IniFormat);
        
    //    MainWindow w;
    AL_MainWindow::MainWindow w(&a, 
        modelMain, 
        //project.data(), 
        //projectLibrary.data(), 
        //fpga.data(), 
        //library.data(), 
        //mediator.data(),
        nullptr
    );
    w.show();
    a.processEvents();
    //w.onLibrarySearch();
    
    emit AwmProperties::Inst()->signalAwmPropGlobalLibraryDefaultChanged(AwmProperties::Inst()->getDir_GlobalLibrary_Default());
    emit AwmProperties::Inst()->signalAwmPropProjectDefaultChanged(AwmProperties::Inst()->Project_Default()->Dir());
    emit AwmSignal::GetInst()->signalAppManualReloadRun();
    emit AwmSignal::GetInst()->signalAppPostInitDone();

    return a.exec();
}
