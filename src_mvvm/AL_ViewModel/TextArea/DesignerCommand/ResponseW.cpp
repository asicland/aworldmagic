#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/Response.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            ResponseW::ResponseW()
            {

            }

            int  ResponseW::GetValue()
            {
                return _Value;
            }

            void ResponseW::SetValue(int tclRes)
            {
                _Value = tclRes;
            }

            QString ResponseW::GetMsg()
            {
                return _Msg;
            }

            void ResponseW::SetMsg(const QString& str)
            {
                _Msg = str;
            }
        } // end of 'namespace DesignerCommand'
    }
}
