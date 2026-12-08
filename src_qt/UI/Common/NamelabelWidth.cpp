#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: NamelabelWidth.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 5.11.2014
//
// Description:
// Label width calculator for ConnectionEndPoints derived classes.
//-----------------------------------------------------------------------------

#include "NamelabelWidth.h"

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: NamelabelWidth::NamelabelWidth
	//-----------------------------------------------------------------------------
	NamelabelWidth::NamelabelWidth()
	{
	}

	//-----------------------------------------------------------------------------
	// Function: NamelabelWidth::~NamelabelWidth
	//-----------------------------------------------------------------------------
	NamelabelWidth::~NamelabelWidth()
	{
	}

	//-----------------------------------------------------------------------------
	// Function: NamelabelWidth::getTextLength
	//-----------------------------------------------------------------------------
	qreal NamelabelWidth::getTextLength( QString text, QFont font )
	{
		QFontMetrics fontMetrics(font);

	#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
		return fontMetrics.horizontalAdvance( text );
	#else	
		return fontMetrics.width( text );     //. not surported Qt5.11. 부터 지원
	#endif	
	}

	//-----------------------------------------------------------------------------
	// Function: NamelabelWidth::setNameLabel
	//-----------------------------------------------------------------------------
	QString NamelabelWidth::setNameLabel( QString labelName, QFont font, qreal width )
	{
		QFontMetrics fontMetrics(font);
	#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
		qreal shortWidth = fontMetrics.horizontalAdvance(labelName);
	#else	
		qreal shortWidth = fontMetrics.width(labelName);     //. not surported Qt5.11. 부터 지원
	#endif	
		QString shortLabel = labelName;

		if ( shortWidth + MIDDLE + PADDING > width )
		{
			for (int i = 1; i < labelName.size(); ++i)
    		{
	    		shortLabel = labelName.left(labelName.size() - i);
	#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))			
				shortWidth = fontMetrics.horizontalAdvance(shortLabel);
	#else			
				shortWidth = fontMetrics.width(shortLabel);     //. not surported Qt5.11. 부터 지원
	#endif


    			if ( shortWidth + MIDDLE + PADDING < width  )
	    		{
		    		// Replace the last letters with ...
					return shortLabel.left(shortLabel.size() - 2) + "...";
    			}
			}
		}

		return shortLabel;
	}

}; // end of 'namespace AL_UI'