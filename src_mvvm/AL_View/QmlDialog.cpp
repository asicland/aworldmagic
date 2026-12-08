#include <AL_View/BuildOptions.h>
#include "QmlDialog.h"

namespace AL_View
{

    QmlDialog::QmlDialog(QSharedPointer<AL_Interface::View> viewBase, QWidget* parent)
        : QDialog(parent)
        , m_ViewBase(viewBase)
        , m_layout(nullptr)
    {
        // Set dialog properties
        setWindowTitle(m_ViewBase->GetName());
        setModal(true);
        int w = m_ViewBase->width();
        int h = m_ViewBase->height();
        resize(w, h);

        // Create layout
        m_layout = new QVBoxLayout(this);
        m_layout->setContentsMargins(0, 0, 0, 0);

        // Create QQuickWidget
        //m_ViewBase = new QQuickWidget(this);
        //m_ViewBase->setResizeMode(QQuickWidget::SizeRootObjectToView);
        //m_ViewBase->setSource(qmlUrl);

        // Connect status changed signal
        connect(m_ViewBase.get(), &QQuickWidget::statusChanged, this, &QmlDialog::onStatusChanged);

        QQuickItem* rootObject = m_ViewBase->rootObject();
        connect(rootObject, SIGNAL(accepted()), this, SLOT(accept()));
        connect(rootObject, SIGNAL(rejected()), this, SLOT(reject()));


        // Add QQuickWidget to layout
        m_layout->addWidget(m_ViewBase.get());

        // Check for errors
        if (m_ViewBase->status() == QQuickWidget::Error) {
            qWarning() << "Error loading QML:" << m_ViewBase->errors();
        }
    }

    QmlDialog::~QmlDialog()
    {
        // QQuickWidget will be deleted by parent
    }

    void QmlDialog::setContextProperty(const QString& name, QObject* object)
    {
        if (m_ViewBase) {
            m_ViewBase->rootContext()->setContextProperty(name, object);
        }
    }

    void QmlDialog::accept()
    {
        // Emit signal to QML before closing
        /*QQuickItem* rootObject = m_ViewBase->rootObject();
        if (rootObject) {
            QMetaObject::invokeMethod(rootObject, "onAccepted");
        }*/
        QDialog::accept();
    }

    void QmlDialog::reject()
    {
        // Emit signal to QML before closing
        /*QQuickItem* rootObject = m_ViewBase->rootObject();
        if (rootObject) {
            QMetaObject::invokeMethod(rootObject, "onRejected");
        }*/
        QDialog::reject();
    }

    void QmlDialog::onStatusChanged(QQuickWidget::Status status)
    {
        if (status == QQuickWidget::Ready) {
            // QML is loaded, you can now connect signals
            QQuickItem* rootObject = m_ViewBase->rootObject();
            if (rootObject) {
                // Example: Connect QML signal to C++ slot
                QObject::connect(rootObject, SIGNAL(closeDialog()), this, SLOT(accept()));
            }
        }
        else if (status == QQuickWidget::Error) {
            qWarning() << "QML Error:" << m_ViewBase->errors();
        }
    }
}