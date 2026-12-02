# SUBDIRS master list (included from mode AWorldMagic.pro)
# AWM_MODE_ROOT must be set before this include.

TEMPLATE = subdirs

CONFIG += ordered

# src_qt/Python (libPython) was removed with VS2026; Designer Python cmds stay in AL_Behavior.
SUBDIRS = \
    AL_Comm \
    AL_Sim \
    AL_Theme \
    QXlsx \
    IPXACTModels \
    KactusAPI \
    AWorldMagicAPI \
    AL_Signal2 \
    UI_View \
    UI_EditorEx2 \
    UI \
    AL_Interface \
    AL_Behavior \
    AL_Model \
    AL_ViewModel \
    AL_View \
    AL_Factory \
    AL_MainWindow \
    BaseLayOut

QXlsx.subdir = OpenSource/QXlsx

# Each subdir contains <TARGET>.pro (stub) that includes ../../common/<TARGET>.pri

# Build order: libraries first, then application
AL_Comm.depends =
AL_Sim.depends = AL_Comm
AL_Theme.depends =
QXlsx.depends =
IPXACTModels.depends = AL_Comm
KactusAPI.depends = AL_Comm IPXACTModels
AWorldMagicAPI.depends = KactusAPI
AL_Signal2.depends = AL_Comm IPXACTModels KactusAPI
UI_View.depends = AL_Comm AL_Signal2 IPXACTModels KactusAPI
UI_EditorEx2.depends = IPXACTModels KactusAPI UI_View
UI.depends = IPXACTModels KactusAPI UI_View AL_Theme AL_Behavior QXlsx UI_EditorEx2
AL_Interface.depends = AL_Comm IPXACTModels KactusAPI
AL_Behavior.depends = AL_Comm IPXACTModels KactusAPI AL_Interface QXlsx AL_Sim
AL_Model.depends = AL_Comm AL_Interface AWorldMagicAPI IPXACTModels AL_Theme AL_Behavior QXlsx AL_Sim
AL_ViewModel.depends = AL_Interface AWorldMagicAPI IPXACTModels AL_Sim UI
AL_View.depends = AL_Interface AL_Model AL_ViewModel
AL_Factory.depends = AL_Comm AL_Interface AL_Behavior AL_Model AL_ViewModel AL_View
AL_MainWindow.depends = AL_Comm IPXACTModels KactusAPI UI AWorldMagicAPI AL_Interface AL_Factory AL_Theme
BaseLayOut.depends = AL_Comm AL_Theme QXlsx IPXACTModels KactusAPI AWorldMagicAPI AL_Signal2 UI_View UI AL_Interface AL_Behavior AL_Model AL_View AL_ViewModel AL_Factory AL_MainWindow
