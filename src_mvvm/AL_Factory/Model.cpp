#include <AL_Factory/BuildOptions.h>

#include <AL_Factory/Model.h>
#include <AL_Model/Main.h>

namespace AL_Factory
{
	QSharedPointer<AL_Interface::ModelMain> Model::Main()
	{
		QSharedPointer<AL_Interface::ModelMain> modelMain(new AL_Model::Main());
		return modelMain;
	}

}; // end of 'namespace AL_Factory'