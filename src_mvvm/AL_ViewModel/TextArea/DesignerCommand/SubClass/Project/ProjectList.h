#pragma once



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ProjectCommand
            {
                class ProjectList
                {
                private:
                    QSharedPointer<QAbstractItemModel> _ProjectListModel;

                public:
                    ProjectList();

                    ProjectList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();

                    QPair<int, QString> Execute(int argc, const char* argv[]);

                private:
                    //Tcl_Interp* _TCL_Interp;
                    //QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                    //QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalLibraryHandler;
                    //QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                    //QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
                };
            }
        }
    }
}
