#pragma once

#ifdef _DEBUG

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Synthesis
            {

                class TestSynthesis
                {
                private:
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                public:
                    TestSynthesis();
                    TestSynthesis(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    QString Help();
                    QPair<int, QString> Execute(int argc, const char* argv[]);

                private:
                    void UploadConfig();
                    void UploadFile(const QString& localPathFileName, const QString& remotePathFileName);
                    void UploadConfigAndFile(const QString& localPathFileName, const QString& remotePathFileName);
                    void UploadConfigAndFile(const QStringList& localPathFileNameList, const QStringList& remotePathFileNameList);

                    void RunCommand(const QString& cmd);
                    void RunCommand(const QString& cmd, QStringList& resultList);

                    void Test_RUN__dc_shell_xg_t();
                    void Test_RUN__dc_shell_xg_t_1();
                    void Test_RUN__dc_shell_xg_t_2();
                    void Test_RUN__dc_shell_xg_t_3_analyze(); //Simple Analyze
                    void Test_RUN__4_WinConsol();
                };
            }
        }
    }
}

#endif // end of '#ifdef _DEBUG'
