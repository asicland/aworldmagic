#pragma once

#include <tcl.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {

            #define TCL_ARGUMENT_ERROR  10 //(TCL_CODE_USER_MIN+1)
            #define TCL_NOT_FOUND  20
            #define TCL_ALREADY_EXIST  40
            
            class ResponseW
            {
            private:
                int _Value;
                QString _Msg;

            public:
                ResponseW();

            public:
                int  GetValue();
                void SetValue(int tclRes);

                QString GetMsg();
                void SetMsg(const QString& str);
            };

            class ResponseR
            {
            private:
                int _Value;
                QString _Msg;

            public:
                ResponseR(QSharedPointer<ResponseW> resW);
                ResponseR(int res, const QString& resString);
                ResponseR(const QString& reportString);

            public:
                int  GetValue();
                QString GetMsg();
                QString GetReportString();
            };

        } // end of 'namespace DesignerCommand'
    }
}

