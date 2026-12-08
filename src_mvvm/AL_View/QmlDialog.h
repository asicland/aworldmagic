#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>

namespace AL_View
{
    class AL_VIEW_EXPORT QmlDialog : public QDialog
    {
        Q_OBJECT

    public:
        explicit QmlDialog(QSharedPointer<AL_Interface::View> viewBase, QWidget* parent = nullptr);
        ~QmlDialog();

        // Expose C++ objects to QML
        void setContextProperty(const QString& name, QObject* object);

        // Get the QQuickWidget for advanced operations
        //QQuickWidget* quickWidget() const { return m_quickWidget; }

    public slots:
        void accept() override;
        void reject() override;

    private slots:
        void onStatusChanged(QQuickWidget::Status status);

    private:
        QSharedPointer<AL_Interface::View> m_ViewBase;
        QVBoxLayout* m_layout;
    };

}