#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_Interface/View.h>
#include <AL_Interface/ViewModel.h>

namespace AL_View
{
    namespace Main
    {
        class AL_VIEW_EXPORT MenuBar : public AL_Interface::MainMenuBar
        {
            Q_OBJECT

        private:
            QSharedPointer<AL_Interface::ViewModel> _ViewModel;
            
            QHash<EMainMenu, QAction*> _SimulationActionsByMenuId;
            QMenu* _SimulationMenu = nullptr;
            QMenu* _SynthesisMenu = nullptr;
            QAction* _ShowConsoleAction = nullptr;

        public:
            explicit MenuBar(QSharedPointer<AL_Interface::ViewModel> viewModel,
                QApplication* app,
                QMainWindow* wnd);

        private:
            void Setup_MenuBar(QApplication* app, QMainWindow* wnd);
            void Setup_SubMenu_File(QMenuBar* menuBar, QMainWindow* wnd, QApplication* app);

            void Setup_SubMenu_GlobalLibrary(QMenuBar* menuBar, QMainWindow* wnd);
            void Setup_SubMenu_GlobalLibrary_New(QMenu* menu, QMainWindow* wnd);

            void Setup_SubMenu_Prject(QMenuBar* menuBar, QMainWindow* wnd);
            void Setup_SubMenu_Prject_New(QMenu* menu, QMainWindow* wnd);

            void Setup_SubMenu_Simulation(QMenuBar* menuBar, QMainWindow* wnd);
            void Setup_SubMenu_Synthesis(QMenuBar* menuBar, QMainWindow* wnd);

            /*!
             * View: Show Console + Appearance shell for Theme/Accent/Font.
             * Added: 11.09.2026
             */
            void Setup_SubMenu_View(QMenuBar* menuBar, QMainWindow* wnd);

            /*!
             * Help: About (moved from System).
             * Added: 11.09.2026
             */
            void Setup_SubMenu_Help(QMenuBar* menuBar, QMainWindow* wnd);

            void UpdateSimulationSynthesisMenusForProjectVersion();
            void SetProjectVersionMenuEnabled(QMenu* menu, bool enabled);

        private slots:
            void slotProjectManualReloadDone();
            void slotMenuRequestChecked(EMainMenu menuId, bool flag, quintptr toolBarHostId);

        };
    }

};
