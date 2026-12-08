#include <AL_Factory/BuildOptions.h>

#include <AL_Factory/Mvvm.h>

#include <AL_ViewModel/MenuBar/MainMenuBar.h>
#include <AL_View/Main/MenuBar.h>

#include <AL_ViewModel/ToolBar/MainToolBar.h>
#include <AL_View/ToolBar/MainToolBar.h>

#include <AL_ViewModel/ToolBar/RightToolBar.h>
#include <AL_View/ToolBar/RightToolBar.h>

#include <AL_ViewModel/GlobalLibrary/GlobalLibraryTree.h>
#include <AL_View/GlobalLibrary/GlobalLibraryTree.h>

#include <AL_ViewModel/Project/Design.h>
#include <AL_View/Project/Design.h>

#include <AL_ViewModel/Project/File.h>
#include <AL_View/Project/File.h>

#include <AL_ViewModel/Project/LibraryTree.h>
#include <AL_View/Project/LibraryTree.h>

#include <AL_ViewModel/Project/NewProjectDlg.h>
#include <AL_View/Project/NewProjectDlg.h>

#include <AL_View/QmlDialog.h>

#include <AL_ViewModel/TextArea/Log.h>
#include <AL_View/TextArea/Log.h>

#include <AL_ViewModel/TextArea/DesignerShell.h>
#include <AL_View/TextArea/DesignerShell.h>

namespace AL_Factory
{
	QSharedPointer<AL_Interface::MainMenuBar> Mvvm::MainMenuBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QApplication* app, QMainWindow* wnd)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::MainMenuBar(modelMain, nullptr));
		QSharedPointer<AL_Interface::MainMenuBar> view(new AL_View::Main::MenuBar(viewModel, app, wnd));

		return view;
	}

	static QToolBar* s_mainToolBar;
	QSharedPointer<AL_Interface::View> Mvvm::MainToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd)
	{
		QToolBar* mainToolBar = new QToolBar("Main ToolBar", mainWnd);
		s_mainToolBar = mainToolBar;

		// Changed: 02.11.2026 — Each window's toolbar stores that QMainWindow as the click host.
		AL_ViewModel::MainToolBar* mainToolBarViewModel = new AL_ViewModel::MainToolBar(modelMain, nullptr);
		mainToolBarViewModel->SetToolBarHostId(reinterpret_cast<quintptr>(mainWnd));
		QSharedPointer<AL_Interface::ViewModel> viewModel(mainToolBarViewModel);
		QSharedPointer<AL_Interface::View> view(new AL_View::MainToolBar(viewModel, mainWnd));

		mainToolBar->addWidget(view.get());
		mainToolBar->setMovable(false);
		mainToolBar->setFloatable(false);
		mainToolBar->setObjectName("AwmMainToolBar");
		mainWnd->addToolBar(Qt::TopToolBarArea, mainToolBar);

		return view;
	}

	static QToolBar* s_rightToolBar;
	QSharedPointer<AL_Interface::View> Mvvm::RightToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd)
	{
		QToolBar* rightToolBar = new QToolBar("Right ToolBar", mainWnd);
		s_rightToolBar = rightToolBar;
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::RightToolBar(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::RightToolBar(viewModel, nullptr));

		rightToolBar->addWidget(view.get());
		rightToolBar->setMovable(false);
		rightToolBar->setFloatable(false);
		//rightToolBar->setOrientation(Qt::Vertical);
		rightToolBar->setObjectName("AwmRightToolBar");
		mainWnd->addToolBar(Qt::RightToolBarArea, rightToolBar);

		return view;
	}

	QSharedPointer<AL_Interface::View> Mvvm::GlobalLibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget *parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::GlobalLibraryTree(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::GlobalLibraryTree(viewModel, parent));

		return view;
	}

	QSharedPointer<AL_Interface::View> Mvvm::ProjectDesign(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::Project::Design(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::Project::Design(viewModel, parent));

		return view;
	}

	QSharedPointer<AL_Interface::View> Mvvm::ProjectFile(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::Project::File(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::Project::File(viewModel, parent));

		return view;
	}

	QSharedPointer<AL_Interface::View> Mvvm::ProjectLibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::Project::LibraryTree(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::Project::LibraryTree(viewModel, parent));

		return view;
	}

	void Mvvm::ProjectNewProjectDlg(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::Project::NewProjectDlg(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::Project::NewProjectDlg(viewModel, parent));

		AL_View::QmlDialog* dialog = new AL_View::QmlDialog(view, parent);
		dialog->setAttribute(Qt::WA_DeleteOnClose);
		dialog->show();
	}

	QSharedPointer<AL_Interface::View> Mvvm::TextAreaLog(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::TextArea::Log(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::TextArea::Log(viewModel, parent));

		return view;
	}

	QSharedPointer<AL_Interface::View> Mvvm::TextAreaDesignerShell(QSharedPointer<AL_Interface::ModelMain> modelMain, QWidget* parent)
	{
		QSharedPointer<AL_Interface::ViewModel> viewModel(new AL_ViewModel::TextArea::DesignerShell(modelMain, nullptr));
		QSharedPointer<AL_Interface::View> view(new AL_View::TextArea::DesignerShell(viewModel, parent));

		return view;
	}

}; // end of 'namespace AL_Factory'