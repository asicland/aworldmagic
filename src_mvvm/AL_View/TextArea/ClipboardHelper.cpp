#include <AL_View/BuildOptions.h>
#include <AL_View/TextArea/ClipboardHelper.h>

namespace AL_View
{
	namespace TextArea
	{
		ClipboardHelper::ClipboardHelper(QObject* parent)
			: QObject(parent)
		{
		}

		//-----
		// Function: ClipboardHelper::getText()
		// Date: 02.10.2026
		// Returns the system clipboard text so QML DesignerShell can paste into the input line.
		//-----
		QString ClipboardHelper::getText() const
		{
			QClipboard* clipboard = QApplication::clipboard();
			return clipboard ? clipboard->text() : QString();
		}

		void ClipboardHelper::setText(const QString& text)
		{
			QApplication::clipboard()->setText(text);
		}
	}
}

