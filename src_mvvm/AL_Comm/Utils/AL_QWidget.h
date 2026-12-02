#pragma once

namespace AL_Comm
{
	namespace Utils
	{
		class AL_COMM_EXPORT AL_QWidget
		{
		public:
			static bool IsGlobalPosIn(const QWidget* widget, const QPoint& pos);
			static bool MoveTabByIndex(QTabWidget* from, int index, QTabWidget* to);
		};
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'