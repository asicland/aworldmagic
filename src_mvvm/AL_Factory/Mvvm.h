#pragma once

#include <AL_Factory/BuildOptionsH.h>

#include <AL_Interface/View.h>
#include <AL_Interface/Model.h>

namespace AL_Factory
{
	class AL_FACTORY_EXPORT Mvvm
	{
	public:
		static QSharedPointer<AL_Interface::MainMenuBar> MainMenuBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QApplication* app, QMainWindow* wnd);
		static QSharedPointer<AL_Interface::View> MainToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* parent);
		static QSharedPointer<AL_Interface::View> RightToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* parent);

		static QSharedPointer<AL_Interface::View> GlobalLibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget *parent);
		
		static QSharedPointer<AL_Interface::View> ProjectDesign(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent);
		static QSharedPointer<AL_Interface::View> ProjectFile(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent);
		static QSharedPointer<AL_Interface::View> ProjectLibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent);
		static void ProjectNewProjectDlg(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent);
		
		static QSharedPointer<AL_Interface::View> TextAreaLog(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent);
		static QSharedPointer<AL_Interface::View> TextAreaDesignerShell(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent);

		
	};

}