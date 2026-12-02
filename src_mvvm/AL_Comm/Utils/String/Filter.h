#pragma once

namespace AL_Comm
{
	namespace Utils
	{
		namespace String
		{
			class AL_COMM_EXPORT Filter
			{
			public:
				static bool IsAvail(QString const& filterString, QString const& itemName);
			};

		} // end of 'namespace String'
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'