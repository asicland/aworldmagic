#include <AL_Model/BuildOptions.h>
/*
 *      Created on: 11.6.2024
 *      Author: P.H.G
 *      Filename: FileModel.cpp
 *      Project: AWM
 *      Description :
 *          The model that contains the FPGA Items to display.
 */


#include "FileModel.h"

namespace AL_Model
{

    namespace Project
    {

        namespace Model
        {
            // Changed: 05.10.2026 — Drop Open Folder connect; ViewModel calls OpenContainingFolder.
            //-----------------------------------------------------------------------------
            // Function: FileModel::FileModel()
            //-----------------------------------------------------------------------------
            FileModel::FileModel(QObject* parent) :
                QFileSystemModel(parent),
                rootItem_()
            {
            }

            //-----------------------------------------------------------------------------
            // Function: FileModel::~FileModel()
            //-----------------------------------------------------------------------------
            FileModel::~FileModel()
            {
            }

            void FileModel::ChangeProjectPath(const QString& prjPath)
            {
                this->setRootPath(prjPath);
            }

            int FileModel::columnCount(const QModelIndex& parent) const
            {
                //int columnCnt = QFileSystemModel::columnCount(parent);
                return 1;// columnCnt;
            }

    } // end of 'namespace Model'

} // end of 'namespace Project'

} //end of 'namespace AL_ViewModel'