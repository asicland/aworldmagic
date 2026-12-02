# AL_Sim sources. Included from mode/<TARGET>/<TARGET>.pro

DEFINES += AL_SIM_DLL
QT += xml

PRECOMPILED_HEADER = $$AWM_REPO_ROOT/src_mvvm/AL_Sim/BuildOptions.h

LIBS += -L$$AWM_LIB_DIR -lAL_Comm

SOURCES += \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/BuildOptions.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/Regression.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/Synthesis.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/ToolServer.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/TestBench.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/TestCase.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Loader/Base_sim_configloader.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Loader/Json_sim_configloader.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Factory/Factory.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/FileSync/Item/Item_filesync_item.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Item/Item.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Item/ItemList.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Loader/Base_sim_testcase.cpp \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Loader/Xml_sim_testcase.cpp \

HEADERS += \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/BuildOptions.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/BuildOptionsH.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/Regression.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/Synthesis.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/ToolServer.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/TestBench.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Item/TestCase.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Loader/Base.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Config/Loader/Json.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Header.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/Factory/Factory.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/FileSync/Item/Item.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Item/Item.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Item/ItemList.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Loader/Base.h \
    $$AWM_REPO_ROOT/src_mvvm/AL_Sim/TestCase/Loader/Xml.h \
