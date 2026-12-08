#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/ComponentEditorCurContext.h>

#include <UI/DrawingBoard/DrawingBoard.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                namespace
                {
                    QWidget* ResolveFocusedDesignTabWidget(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        QString& errorText)
                    {
                        if (!modelMain || modelMain->ModelWindow().isNull()) {
                            errorText = QString("[ ERROR ] | ComponentEditor | cur | Model error.\n"
                                "    : ModelWindow is not available.\n"
                                "    : Register the main window before using componenteditor commands.");
                            return nullptr;
                        }

                        AL_UI::DrawingBoard* designTab = modelMain->ModelWindow()->ActiveDesignTab();
                        if (!designTab) {
                            errorText = QString("[ ERROR ] | ComponentEditor | cur | DesignTab error.\n"
                                "    : DesignTab is not available.");
                            return nullptr;
                        }

                        if (designTab->count() <= 0 || designTab->currentIndex() < 0) {
                            errorText = QString("[ ERROR ] | ComponentEditor | cur | Tab error.\n"
                                "    : No focused tab in DesignTab.");
                            return nullptr;
                        }

                        QWidget* focused = designTab->currentWidget();
                        if (!focused) {
                            focused = designTab->widget(designTab->currentIndex());
                        }

                        if (!focused) {
                            errorText = QString("[ ERROR ] | ComponentEditor | cur | Tab error.\n"
                                "    : No focused tab in DesignTab.");
                        }

                        return focused;
                    }
                }

                bool ResolveFocusedComponentEditorTab(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    QWidget*& outFocusedTab,
                    QString& errorText)
                {
                    outFocusedTab = ResolveFocusedDesignTabWidget(modelMain, errorText);
                    return outFocusedTab != nullptr;
                }

                bool TryResolveBusInterfacePortMapView(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    AL_UI::BusInterfacePortMapViewContext& out,
                    QString& errorText)
                {
                    QWidget* focusedTab = nullptr;
                    if (!ResolveFocusedComponentEditorTab(modelMain, focusedTab, errorText)) {
                        return false;
                    }

                    return AL_UI::TryResolveBusInterfacePortMapView(focusedTab, out, errorText);
                }
            }
        }
    }
}
