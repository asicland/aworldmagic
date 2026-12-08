/*
 *      Created on: 11.6.2024
 *      Author: P.H.G
 *      Filename: FileModel.h
 *      Project: AWM
 *      Description :
 *          The model that contains the FPGA Items to display.
 */
#pragma once
#include <AL_Model/BuildOptionsH.h>

namespace AL_Model
{
    namespace Project
    {
        namespace Model
        {
            //-----------------------------------------------------------------------------
            //! The model that contains the FPGA Items to display.
            //-----------------------------------------------------------------------------
            class FileModel : public QFileSystemModel
            {
                Q_OBJECT

            public:
                FileModel(QObject* parent = 0);
                virtual ~FileModel();

            public:
                void ChangeProjectPath(const QString& prjPath);

            public:
                int columnCount(const QModelIndex& parent = QModelIndex()) const override;

            private:
                AL_KactusAPI::LibraryItem* rootItem_;
            };

        } // end of 'namespace Model'
    } // end of 'namespace Project'
} //end of 'namespace AL_ViewModel'

