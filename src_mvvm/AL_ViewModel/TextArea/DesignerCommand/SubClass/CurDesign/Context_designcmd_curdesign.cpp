#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Context.h>
#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Common/DesignWidget.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorByProjectDesign.h>


namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                namespace
                {
                    // Changed: 17.12.2026 — Log prefix is CurDesign after the command moved off ipxact.
                    QWidget* ResolveFocusedDesignTabWidget(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        QString& errorText)
                    {
                        if (!modelMain || modelMain->ModelWindow().isNull()) {
                            errorText = QString("[ ERROR ] | CurDesign | Model error.\n"
                                "    : ModelWindow is not available.\n"
                                "    : Register the main window before using curdesign commands.");
                            return nullptr;
                        }

                        AL_UI::DrawingBoard* designTab = modelMain->ModelWindow()->ActiveDesignTab();
                        if (!designTab) {
                            errorText = QString("[ ERROR ] | CurDesign | DesignTab error.\n"
                                "    : DesignTab is not available.");
                            return nullptr;
                        }

                        if (designTab->count() <= 0 || designTab->currentIndex() < 0) {
                            errorText = QString("[ ERROR ] | CurDesign | Tab error.\n"
                                "    : No focused tab in DesignTab.");
                            return nullptr;
                        }

                        QWidget* focused = designTab->currentWidget();
                        if (!focused) {
                            focused = designTab->widget(designTab->currentIndex());
                        }

                        if (!focused) {
                            errorText = QString("[ ERROR ] | CurDesign | Tab error.\n"
                                "    : No focused tab in DesignTab.");
                        }

                        return focused;
                    }

                    bool ResolveDesignVlnvFromComponentEditor(
                        AL_UI::ComponentEditorByProjectDesign* editor,
                        const QSharedPointer<AL_KactusAPI::ProjectDesignHandler>& projectDesignHandler,
                        VLNV& designVlnv)
                    {
                        const QSharedPointer<AL_IPXACTModels::Component> component = editor->getComponent();
                        if (!component || !projectDesignHandler) {
                            return false;
                        }

                        for (const QSharedPointer<AL_IPXACTModels::View>& view : *component->getViews()) {
                            if (!view || !view->isHierarchical()) {
                                continue;
                            }

                            if (view->getDesignConfigurationInstantiationRef().isEmpty()) {
                                continue;
                            }

                            const VLNV hierRef = component->getHierRef(view->name());
                            if (!hierRef.isValid()) {
                                continue;
                            }

                            const VLNV resolvedDesignVlnv = projectDesignHandler->getDesignVLNV(hierRef);
                            if (resolvedDesignVlnv.isValid()) {
                                designVlnv = resolvedDesignVlnv;
                                return true;
                            }
                        }

                        return false;
                    }
                }

                //-----
                // Function: ResolveCurDesignVlnvs()
                // Changed: 17.12.2026 — Called by the top-level curdesign command. Log prefix is CurDesign.
                //-----
                bool ResolveCurDesignVlnvs(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    CurDesignVlnvPair& out,
                    QString& errorText)
                {
                    QWidget* focused = ResolveFocusedDesignTabWidget(modelMain, errorText);
                    if (!focused) {
                        return false;
                    }

                    AL_UI::DesignWidget* designWidget = dynamic_cast<AL_UI::DesignWidget*>(focused);
                    if (designWidget != nullptr) {
                        out.ComponentVlnv = designWidget->getDocumentVLNV();
                        out.DesignVlnv = designWidget->getIdentifyingVLNV();
                        return true;
                    }

                    AL_UI::ComponentEditorByProjectDesign* editor = dynamic_cast<AL_UI::ComponentEditorByProjectDesign*>(focused);
                    if (editor != nullptr) {
                        out.ComponentVlnv = editor->getDocumentVLNV();

                        if (!modelMain->ModelProject()) {
                            errorText = QString("[ ERROR ] | CurDesign | Model error.\n"
                                "    : ModelProject is not available.");
                            return false;
                        }

                        const QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler =
                            modelMain->ModelProject()->GetProjectDesignHandler();
                        if (!ResolveDesignVlnvFromComponentEditor(editor, projectDesignHandler, out.DesignVlnv)) {
                            errorText = QString("[ ERROR ] | CurDesign | Design configuration error.\n"
                                "    : The focused ComponentEditor has no view with a resolvable design configuration.");
                            return false;
                        }

                        return true;
                    }

                    errorText = QString("[ ERROR ] | CurDesign | Tab type error.\n"
                        "    : The focused tab must be a DesignWidget (design diagram) or ComponentEditor (component editor).\n"
                        "    : ComponentEditorEx, text editors, and other tab types are not supported.");
                    return false;
                }
            }
        }
    }
}
