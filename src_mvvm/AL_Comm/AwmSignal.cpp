#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Comm/AwmSignal.h>


static AwmSignal* _Inst = NULL;

void AwmSignal::CreateInst(QApplication* app)
{
	if (_Inst == NULL) {
		_Inst = new AwmSignal(app);
	}
}

AwmSignal* AwmSignal::GetInst() { return _Inst; }

bool AwmSignal::IsApplicationShuttingDown()
{
	return AwmAppLifecycle::IsApplicationShuttingDown();
}

void AwmSignal::RequestApplicationShutdown()
{
	if (!AwmAppLifecycle::RequestApplicationShutdown())
	{
		return;
	}
	if (_Inst != nullptr)
	{
		emit _Inst->signalAppAboutToQuit();
	}
}

AwmSignal::AwmSignal(QApplication* app) : QObject(app)
{
    app->installEventFilter(this);
	connect(app, &QCoreApplication::aboutToQuit, this, [this]() {
		RequestApplicationShutdown();
	});
}

// Forward declare QAbstractMetaCallEvent structure
// Based on Qt 6.9.3 source: QAbstractMetaCallEvent : public QEvent
// Members: int signalId_, const QObject* sender_, QSemaphore* semaphore_
struct QAbstractMetaCallEventAccessor
{
    // QEvent base (size varies)
    char qeventBase[sizeof(QEvent)];
    // QAbstractMetaCallEvent members
    int signalId_;
    const QObject* sender_;
    // QSemaphore* semaphore_; // Skip this for now, it's after sender_
};


bool AwmSignal::eventFilter(QObject* obj, QEvent* event)
{
    // QEvent::MetaCall indicates a signal/slot invocation
    if (event->type() == QEvent::MetaCall)
    {
        QString className = QString::fromLatin1(obj->metaObject()->className());
        QString timestamp = QTime::currentTime().toString("hh:mm:ss.zzz");
        
        //qDebug() << QString("[QEvent::MetaCall] %1 emitted at %2").arg(className, timestamp);
    }

    return QObject::eventFilter(obj, event);
}

void AwmSignal::RegisterQObject(QObject* pObject)
{
    if (!pObject)
        return;

    auto metaObject = pObject->metaObject();
    int slotIndex = this->metaObject()->indexOfSlot("slotSignalMonitor()");

    for (int i = 0; i != metaObject->methodCount(); ++i)
    {
        auto method = metaObject->method(i);
        if (method.methodType() != QMetaMethod::Signal) // We want to connect all the signals. We don't care about the other methods
            continue;

        QMetaObject::connect(pObject, i, this, slotIndex, Qt::AutoConnection, nullptr);
    }
}

void AwmSignal::UnRegisterQObject(QObject* pObject)
{
	Q_UNUSED(pObject);
}

//-----
// Function: AwmSignal::RequestDrawModeToolButtons()
// Date: 14.09.2026
// Keep the six draw-mode toolbar icons in sync with diagram mode_ (radio).
//-----
void AwmSignal::RequestDrawModeToolButtons(EDrawMode mode, quintptr toolBarHostId, bool drawModeSupported)
{
	emit signalMenuRequestChecked(EMainMenu::Design_Tool_Select,
		drawModeSupported && mode == EDrawMode::MODE_SELECT, toolBarHostId);
	emit signalMenuRequestChecked(EMainMenu::Design_Interconnection_Tool,
		drawModeSupported && mode == EDrawMode::MODE_CONNECT, toolBarHostId);
	emit signalMenuRequestChecked(EMainMenu::Design_Interface_Tool,
		drawModeSupported && mode == EDrawMode::MODE_INTERFACE, toolBarHostId);
	emit signalMenuRequestChecked(EMainMenu::Design_Drafting_Tool,
		drawModeSupported && mode == EDrawMode::MODE_DRAFT, toolBarHostId);
	emit signalMenuRequestChecked(EMainMenu::Design_Toggle_Off_Page_Tool,
		drawModeSupported && mode == EDrawMode::MODE_TOGGLE_OFFPAGE, toolBarHostId);
	emit signalMenuRequestChecked(EMainMenu::Design_Label,
		drawModeSupported && mode == EDrawMode::MODE_LABEL, toolBarHostId);
}

void AwmSignal::slotSignalMonitor()
{
    auto i = senderSignalIndex(); // The signal that fired this slot
    auto signal = sender()->metaObject()->method(i);
    //qDebug() << "[SIGNAL_Monitor] " << sender() << signal.methodSignature();
}
