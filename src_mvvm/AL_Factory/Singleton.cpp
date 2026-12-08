#include <AL_Factory/BuildOptions.h>
#include <AL_Factory/Singleton.h>

#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Enum/MainMenu.h>
#include <AL_Model/Enum/IPXactType.h>
#include <AL_Model/Enum/QtItemDataRole.h>
#include <AL_Model/Enum/WorkType.h>
#include <AL_Model/Enum/LogType.h>

#include <AL_Behavior/Factory.h>

namespace AL_Factory
{
	void Singletone::Create(QApplication* app)
	{

        AwmConst::CreateInst();
        AwmProperties::CreateInst();
        AwmConsole::CreateInst();
        AwmSignal::CreateInst(app);
        AwmSignal2::CreateInst(app);
               

        AL_Behavior::MassMgr::CreateInst();
        
        
        qmlRegisterSingletonType<AL_Model::Enum::MainMenu>("AL_Model", 1, 0, "EnumMainMenu",
            [](QQmlEngine* engine, QJSEngine* scriptEngine) -> QObject* {
                Q_UNUSED(engine)
                    Q_UNUSED(scriptEngine)
                    return new AL_Model::Enum::MainMenu();
            });

        qmlRegisterSingletonType<AL_Model::Enum::IPXactType>("AL_Model", 1, 0, "EnumIPXactType",
            [](QQmlEngine* engine, QJSEngine* scriptEngine) -> QObject* {
                Q_UNUSED(engine)
                    Q_UNUSED(scriptEngine)
                    return new AL_Model::Enum::IPXactType();
            });

        qmlRegisterSingletonType<AL_Model::Enum::QtItemDataRole>("AL_Model", 1, 0, "EnumQtItemDataRole",
            [](QQmlEngine* engine, QJSEngine* scriptEngine) -> QObject* {
                Q_UNUSED(engine)
                    Q_UNUSED(scriptEngine)
                    return new AL_Model::Enum::QtItemDataRole();
            });

        qmlRegisterSingletonType<AL_Model::Enum::WorkType>("AL_Model", 1, 0, "EnumWorkType",
            [](QQmlEngine* engine, QJSEngine* scriptEngine) -> QObject* {
                Q_UNUSED(engine)
                Q_UNUSED(scriptEngine)
                return new AL_Model::Enum::WorkType();
            });

        qmlRegisterSingletonType<AL_Model::Enum::LogType>("AL_Model", 1, 0, "EnumLogType",
            [](QQmlEngine* engine, QJSEngine* scriptEngine) -> QObject* {
                Q_UNUSED(engine)
                Q_UNUSED(scriptEngine)
                return new AL_Model::Enum::LogType();
            });
	}

}