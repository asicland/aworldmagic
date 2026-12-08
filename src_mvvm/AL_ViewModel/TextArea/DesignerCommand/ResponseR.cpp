#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/Response.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            ResponseR::ResponseR(QSharedPointer<ResponseW> resW)
            {
                _Value = resW->GetValue();
                _Msg = resW->GetMsg();
            }

            ResponseR::ResponseR(int res, const QString& resString)
            {
                _Value = res;
                _Msg = resString;
            }

            ResponseR::ResponseR(const QString& reportString)
            {
                // Parse reportString format: 
                // "Value=6\n===== Begin of Message =====\nmessage content===== End of Message =====\n"
                // Initialize with default values
                _Value = 0;
                _Msg = "";

                // Find the Value line
                int valueLineEnd = reportString.indexOf('\n');
                if (valueLineEnd > 0)
                {
                    QString valueLine = reportString.left(valueLineEnd);
                    if (valueLine.startsWith("Value="))
                    {
                        QString valueStr = valueLine.mid(6); // Skip "Value="
                        bool ok;
                        int value = valueStr.toInt(&ok);
                        if (ok)
                        {
                            _Value = value;
                        }
                    }
                }

                // Find the message between begin and end markers
                QString beginMarker = "===== Begin of Message =====";
                QString endMarker = "===== End of Message =====";
                
                int beginIndex = reportString.indexOf(beginMarker);
                int endIndex = reportString.indexOf(endMarker);
                
                if (beginIndex != -1 && endIndex != -1 && endIndex > beginIndex)
                {
                    // Extract message content between markers
                    int msgStart = beginIndex + beginMarker.length();
                    // Skip the newline after begin marker if present
                    if (msgStart < reportString.length() && reportString[msgStart] == '\n')
                    {
                        msgStart++;
                    }
                    // Extract up to (but not including) the end marker
                    int msgLength = endIndex - msgStart;
                    if (msgLength > 0)
                    {
                        _Msg = reportString.mid(msgStart, msgLength);
                    }
                }
            }

            int  ResponseR::GetValue()
            {
                return _Value;
            }

            
            QString ResponseR::GetMsg()
            {
                return _Msg;
            }

            QString ResponseR::GetReportString()
            {
                QString str;
                //str = QString("Value=%1\n").arg(_Value);
                //str += QString("===== Begin of Message =====\n");
                str += _Msg;
                //str += QString("\n===== End of Message =====");
                return str;
            }
        } // end of 'namespace DesignerCommand'
    }
}
