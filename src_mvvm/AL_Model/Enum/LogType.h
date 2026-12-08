#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>

namespace AL_Model
{
    namespace Enum
    {
        class AL_MODEL_EXPORT LogType : public QObject
        {
            Q_OBJECT

        public:
            explicit LogType(QObject* parent = nullptr);

            // Expose enum values as properties for easy access in QML
            Q_PROPERTY(int Info READ getInfo CONSTANT)
            Q_PROPERTY(int Error READ getError CONSTANT)
            Q_PROPERTY(int Warning READ getWarning CONSTANT)
            Q_PROPERTY(int Exception READ getException CONSTANT)
            Q_PROPERTY(int Undefined READ getUndefined CONSTANT)
            Q_PROPERTY(int Seperator READ getSeperator CONSTANT)

            int getInfo() const { return static_cast<int>(ELogType::Info); }
            int getError() const { return static_cast<int>(ELogType::Error); }
            int getWarning() const { return static_cast<int>(ELogType::Warning); }
            int getException() const { return static_cast<int>(ELogType::Exception); }
            int getUndefined() const { return static_cast<int>(ELogType::Undefined); }
            int getSeperator() const { return static_cast<int>(ELogType::Seperator); }
        };
    }
}
