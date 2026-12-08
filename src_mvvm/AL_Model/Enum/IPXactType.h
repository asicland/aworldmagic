#pragma once

#include <AL_Model/BuildOptionsH.h>


namespace AL_Model
{
    namespace Enum
    {
        class AL_MODEL_EXPORT IPXactType : public QObject
        {
            Q_OBJECT
            //Q_ENUM(VLNV::IPXactType)

        public:
            explicit IPXactType(QObject* parent = nullptr);

            // Expose enum values as properties for easy access in QML
            Q_PROPERTY(int BusDefinition READ getBusDefinition CONSTANT)
            Q_PROPERTY(int Component READ getComponent CONSTANT)
            Q_PROPERTY(int Design READ getDesign CONSTANT)
            Q_PROPERTY(int GeneratorChain READ getGeneratorChain CONSTANT)
            Q_PROPERTY(int Abstractor READ getAbstractor CONSTANT)
            Q_PROPERTY(int DesignConfiguration READ getDesignConfiguration CONSTANT)
            Q_PROPERTY(int AbstractionDefinition READ getAbstractionDefinition CONSTANT)
            Q_PROPERTY(int Catalog READ getCatalog CONSTANT)
            Q_PROPERTY(int ComDefinition READ getComDefinition CONSTANT)
            Q_PROPERTY(int ApiDefinition READ getApiDefinition CONSTANT)
            Q_PROPERTY(int Invalid READ getInvalid CONSTANT)

            int getBusDefinition() const { return static_cast<int>(VLNV::BUSDEFINITION); }
            int getComponent() const { return static_cast<int>(VLNV::COMPONENT); }
            int getDesign() const { return static_cast<int>(VLNV::DESIGN); }
            int getGeneratorChain() const { return static_cast<int>(VLNV::GENERATORCHAIN); }
            int getAbstractor() const { return static_cast<int>(VLNV::ABSTRACTOR); }
            int getDesignConfiguration() const { return static_cast<int>(VLNV::DESIGNCONFIGURATION); }
            int getAbstractionDefinition() const { return static_cast<int>(VLNV::ABSTRACTIONDEFINITION); }
            int getCatalog() const { return static_cast<int>(VLNV::CATALOG); }
            int getComDefinition() const { return static_cast<int>(VLNV::COMDEFINITION); }
            int getApiDefinition() const { return static_cast<int>(VLNV::APIDEFINITION); }
            int getInvalid() const { return static_cast<int>(VLNV::INVALID); }
        };
    }
}