# Linux-only static convenience lib for Bus/Abs Definition Ex2.
# Own MOC_DIR/OBJECTS_DIR so leftover UI/moc/moc_AbstractionPorts*.cpp
# (generated from legacy AL_UI headers) cannot mix with AL_UI_*_EDITOR.

DEFINES += AL_UI_DLL

PRECOMPILED_HEADER = $$AWM_REPO_ROOT/src_qt/UI/BuildOptions.h

CONFIG += object_parallel_to_source

SOURCES += \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbsDefGroup.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbsDefParameterReferenceCounter.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbsDefParameterReferenceTree.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionEditor.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionPortsSortFilter.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionSignalRow.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsDelegate.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsEditor.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsModel.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsView.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionTransactionalPortsDelegate.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionTransactionalPortsSortFilter.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionWirePortsDelegate.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionWirePortsSortFilter.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/QualifierEditor.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/BusDefGroup.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/BusDefinitionEditor.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/BusDefinitionParameterReferenceTree.cpp \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/SystemGroupListEditor.cpp

HEADERS += \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbsDefGroup.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbsDefParameterReferenceCounter.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbsDefParameterReferenceTree.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionEditor.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionPortsSortFilter.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionSignalRow.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsDelegate.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsEditor.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsModel.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionPortsView.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionTransactionalPortsDelegate.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionTransactionalPortsSortFilter.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionWirePortsDelegate.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/AbstractionWirePortsSortFilter.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/LogicalPortColumns.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/QualifierData.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/AbstractionDefinitionEditorEx2/QualifierEditor.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/BusDefGroup.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/BusDefinitionEditor.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/BusDefinitionParameterReferenceTree.h \
    $$AWM_REPO_ROOT/src_qt/UI/Editor/BusDefinitionEditorEx2/SystemGroupListEditor.h
