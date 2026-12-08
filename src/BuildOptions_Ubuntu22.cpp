#include <AL_Comm/BuildOptions.h>

//#define AWorldMagic_DATA_ROOT_DEFINE  "/home/hthwang/dev2/gitdev/al_sw_tools/AWorldMagic/appdata"

//const char* AWorldMagic_DATA_ROOT = AWorldMagic_DATA_ROOT_DEFINE;
//const char* AWorldMagic_DATA_INI_ROOT = AWorldMagic_DATA_ROOT_DEFINE"/ini";
const char* AWorldMagic_Organization = "Asicland";
const char* AWorldMagic_Application_Name = "BaseLayOut";

QString AWorldMagic_Ini_Path()
{
    QString homeDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
    return homeDir + "/AWorldMagicData/ini";
}
