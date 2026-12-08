#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        class VerilogGenerator : public AL_Interface::BehaviorIPXact_VerilogGenerator
        {
        private:

        public:
            explicit VerilogGenerator();

        public:
            bool Generate(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> prjLibHdl,
                const VLNV& designVlnv,
                const QString& outputDirectory
            ) override final;

            /*!
             * Generate one view into the component XML directory.
             * Added: 08.12.2026
             *
             * @param [in] prjDesignHdl Open project design handler.
             * @param [in] prjLibHdl Open project library handler.
             * @param [in] designVlnv Component to generate.
             * @param [in] viewName View whose design configuration is generated.
             * @param [in] outputDirectory Directory of the component XML.
             * @return False when the view, design, or output directory cannot be used.
             */
            bool GenerateForView(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> prjLibHdl,
                const VLNV& designVlnv,
                const QString& viewName,
                const QString& outputDirectory
            ) override final;
        };
    }
};

