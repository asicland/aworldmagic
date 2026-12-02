#pragma once

#include <AL_Comm/BuildOptions.h>
#include "AwmProperties.h"

class AwmProperties_Win : public AwmProperties {

	Q_OBJECT

public:
	virtual QString getGuiHelpDataPathName_QtHelpCollection_QHC() override;  //Component 
	virtual QString getGuiHelpDataPathName_QtCompressHelp_QCH() override;  //Compres 

	virtual QString getAwshExe();
	virtual QString getCopyExe();
	virtual QString getCshExe();
	virtual QString getPy3Exe();

	
};