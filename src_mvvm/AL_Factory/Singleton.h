#pragma once

namespace AL_Factory
{
	class AL_FACTORY_EXPORT Singletone
	{
	public:
		static void Create(QApplication* app);
	};

}