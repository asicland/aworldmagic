#pragma once

class AwmProperties_Linux : public AwmProperties {

public:
	virtual QString getAwmDataRootPath();
	virtual QString getBaseLayOutName();
	virtual QString getGuiHelpDataPathName_QtHelpCollection_QHC() override;  //Component 
	virtual QString getGuiHelpDataPathName_QtCompressHelp_QCH() override;  //Compres 

	virtual QString getAwshExe();
	virtual QString getCopyExe();
	virtual QString getCshExe();
	virtual QString getPy3Exe();
};