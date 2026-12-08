#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/DrawingBoard/DrawingBoard.h>

#include "utility.h"

namespace AL_MainWindow
{

    Utility::Utility()
    {

    }

    TabDocumentLookupResult Utility::FindTabDocumentByVlnv(
        AL_UI::DrawingBoard* board, VLNV const& vlnv)
    {
        TabDocumentLookupResult result;
        if (!board || !vlnv.isValid()) {
            return result;
        }

        for (int i = 0; i < board->count(); ++i) {
            AL_UI::TabDocument* document =
                dynamic_cast<AL_UI::TabDocument*>(board->widget(i));
            if (document && document->getIdentifyingVLNV() == vlnv) {
                result.TabIndex = i;
                result.Document = document;
                return result;
            }
        }

        return result;
    }

    bool Utility::ActivateTabDocumentByVlnv(
        AL_UI::DrawingBoard* board, VLNV const& vlnv)
    {
        const TabDocumentLookupResult lookup = FindTabDocumentByVlnv(board, vlnv);
        if (lookup.TabIndex < 0 || lookup.Document == nullptr) {
            return false;
        }

        board->setCurrentIndex(lookup.TabIndex);
        return true;
    }

    void Utility::createSingleDirectory(const QString& path)
    {
        QDir dir;
        if (dir.mkdir(path)) {
            qDebug() << "Single directory created:" << path;
        }
        else {
            qWarning() << "Failed to create single directory:" << path;
        }
    }

    bool Utility::copyDirectoryContents(const QString& sourcePath, const QString& destinationPath)
    {
        QDir sourceDir(sourcePath);
        if (!sourceDir.exists()) {
            qWarning() << "Source directory does not exist:" << sourcePath;
            return false;
        }

        QDir destinationDir(destinationPath);
        if (!destinationDir.exists()) {
            if (!destinationDir.mkpath(destinationPath)) {
                qWarning() << "Failed to create destination directory:" << destinationPath;
                return false;
            }
        }

        foreach(QString fileName, sourceDir.entryList(QDir::Files)) {
            QString sourceFilePath = sourceDir.absoluteFilePath(fileName);
            QString destinationFilePath = destinationDir.absoluteFilePath(fileName);
            if (!QFile::copy(sourceFilePath, destinationFilePath)) {
                qWarning() << "Failed to copy file:" << sourceFilePath << "to" << destinationFilePath;
                return false;
            }
        }

        foreach(QString subDirName, sourceDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
            QString sourceSubDirPath = sourceDir.absoluteFilePath(subDirName);
            QString destinationSubDirPath = destinationDir.absoluteFilePath(subDirName);
            if (!copyDirectoryContents(sourceSubDirPath, destinationSubDirPath)) {
                return false;
            }
        }

        return true;
    }


    //-----------------------------------------------------------------------------
    // Function: Utility::copyFile()
    //-----------------------------------------------------------------------------
    bool Utility::copyFile(QObject* parent, const QString& sourcePath, const QString& destinationPath)
    {
        // cp -RP "source patth" "destination path" *
        bool bRet = false;

        QDir dir(destinationPath);

        if (!dir.exists())
        {
            //        if (dir.mkdir(destinationPath)) {

            QString program = AwmProperties::Inst()->getCopyExe();
            QStringList arguments;

            arguments.append("-RP");
            arguments.append(sourcePath);
            arguments.append(destinationPath);

            QProcess* process;

            process = new QProcess(parent);

            process->setProgram(program);
            process->setArguments(arguments);
            process->start();

            if (process->waitForFinished(-1))
            {
                bRet = true;

                QByteArray result = process->readAllStandardOutput();
                qDebug() << "Command output:" << result;
            }

            else
            {
                bRet = false;

                QByteArray error = process->readAllStandardError();
                qDebug() << "Error output:" << error;
            }

            delete process;
            //        }
        }

        return bRet;
    }

	namespace
	{
		constexpr quintptr kBroadcastToolBarHostId = 0;

		quintptr MainToolBarHostId(AL_UI::DrawingBoard* board)
		{
			return reinterpret_cast<quintptr>(board->window());
		}
	}

	//-----
	// Function: Utility::DrawingBoardForToolBarHost()
	// Date: 02.11.2026
	// Maps a toolbar window id to that window's DrawingBoard. Host id 0 is the primary board.
	//-----
	AL_UI::DrawingBoard* Utility::DrawingBoardForToolBarHost(
		quintptr toolBarHostId, AL_UI::DrawingBoard* primaryBoard)
	{
		if (toolBarHostId == 0 || primaryBoard == nullptr)
		{
			return primaryBoard;
		}

		QWidget* hostWindow = reinterpret_cast<QWidget*>(toolBarHostId);
		if (hostWindow == nullptr)
		{
			return primaryBoard;
		}

		if (primaryBoard->window() == hostWindow)
		{
			return primaryBoard;
		}

		const QList<AL_UI::DrawingBoard*> boards = hostWindow->findChildren<AL_UI::DrawingBoard*>();
		for (AL_UI::DrawingBoard* board : boards)
		{
			if (board != nullptr && board->window() == hostWindow)
			{
				return board;
			}
		}

		return primaryBoard;
	}

	void Utility::UpdateZoomTools(AL_UI::DrawingBoard* board)
	{
        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        bool canZoom = doc != 0 && (doc->getFlags() & AL_UI::TabDocument::DOC_ZOOM_SUPPORT);
		const quintptr hostId = MainToolBarHostId(board);

        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Zoom_In, canZoom && doc->getZoomLevel() < doc->getMaxZoomLevel(), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Zoom_Out, canZoom && doc->getZoomLevel() < doc->getMaxZoomLevel(), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Zoom_Original, canZoom, hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Fit_Document_to_View, canZoom, hostId);
	}


    //-----
    // Function: Utility::slotDelegateDrawingBoardCurrentDocumentChanged()
    // Changed: 15.10.2026 — Forward isSenderMainWindow. MainWindow passes true.
    // A tear-off host passes false.
    //-----
    bool Utility::slotDelegateDrawingBoardCurrentDocumentChanged(AL_UI::DrawingBoard* board, int index, bool isSenderMainWindow)
    {
        if (board == nullptr || index < 0 || index >= board->count()) {
            return false;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->widget(index));
        if (doc == nullptr) {
            return false;
        }

        // Reset the draw mode to select.
        if (doc->getFlags() & AL_UI::TabDocument::DOC_DRAW_MODE_SUPPORT)
        {
            doc->setMode(EDrawMode::MODE_SELECT);

            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Component_Instance_Detail, true, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Adhoc_Port_Editor, true, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Configuration_Detail, true, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Interface_Editor, true, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Connection_Editor, true, kBroadcastToolBarHostId);
        }
        else
        {
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Component_Instance_Detail, false, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Adhoc_Port_Editor, false, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Configuration_Detail, false, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Interface_Editor, false, kBroadcastToolBarHostId);
            AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Connection_Editor, false, kBroadcastToolBarHostId);
        }

        // Changed: 14.09.2026 — Always sync draw-mode icons (setMode is no-op if already SELECT).
        AwmSignal::GetInst()->RequestDrawModeToolButtons(
            EDrawMode::MODE_SELECT,
            MainToolBarHostId(board),
            (doc->getFlags() & AL_UI::TabDocument::DOC_DRAW_MODE_SUPPORT) != 0);

		// Changed: 15.10.2026 — Tell docks whether the active tab changed on the main window.
		emit AwmSignal2::GetInst()->signalWindowsDesignTabDocumentChanged(doc, isSenderMainWindow);

        slotDelegateDrawingBoardDocumentContentChanged(board);

        return true;
    }

    bool Utility::slotDelegateDrawingBoardDocumentContentChanged(AL_UI::DrawingBoard* board)
    {
        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
		const quintptr hostId = MainToolBarHostId(board);

        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Tool_Select, (doc != 0 && (doc->isSupportedDrawModes(EDrawMode::MODE_SELECT))), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Interconnection_Tool, (doc != 0 && (doc->isSupportedDrawModes(EDrawMode::MODE_CONNECT))), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Interface_Tool, (doc != 0 && (doc->isSupportedDrawModes(EDrawMode::MODE_INTERFACE))), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Drafting_Tool, (doc != 0 && (doc->isSupportedDrawModes(EDrawMode::MODE_DRAFT))), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Toggle_Off_Page_Tool, (doc != 0 && (doc->isSupportedDrawModes(EDrawMode::MODE_TOGGLE_OFFPAGE))), hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Label, (doc != 0 && (doc->isSupportedDrawModes(EDrawMode::MODE_LABEL))), hostId);

        bool ena = doc != 0 && (doc->getFlags() & AL_UI::TabDocument::DOC_DRAW_MODE_SUPPORT) && !doc->isProtected();
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Verilog_Generator, ena, hostId);
        emit AwmSignal::GetInst()->signalMenuRequestEnabled(EMainMenu::Design_Add_Column, ena, hostId);

        UpdateZoomTools(board);

		return true;
    }

} // end of 'namespace AL_MainWindow'
