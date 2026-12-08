#pragma once


namespace AL_View
{
	namespace TextArea
	{
		class ClipboardHelper : public QObject
		{
			Q_OBJECT

		public:
			explicit ClipboardHelper(QObject* parent = nullptr);

			/*!
			 * Return the current clipboard text so QML can paste into the shell.
			 * Added: 02.10.2026
			 *
			 * DesignerShell cannot call QApplication::clipboard() from QML. Paste
			 * uses this invokable instead of a new public slot name.
			 *
			 * @return Clipboard text, or empty if none.
			 */
			Q_INVOKABLE QString getText() const;

		public slots:
			void setText(const QString& text);
		};
	}
}

