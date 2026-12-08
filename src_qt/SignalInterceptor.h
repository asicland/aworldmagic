// SignalInterceptor.h
#ifndef SIGNALINTERCEPTOR_H
#define SIGNALINTERCEPTOR_H

#include <QObject>
#include <QDebug>
#include <QTime>
#include <QMetaMethod>

// Base class that intercepts signal emissions
class SignalInterceptor : public QObject
{
    Q_OBJECT

protected:
    int qt_metacall(QMetaObject::Call call, int id, void** args) override
    {
        if (call == QMetaObject::InvokeMetaMethod)
        {
            QMetaMethod method = metaObject()->method(id);
            if (method.methodType() == QMetaMethod::Signal)
            {
                QString className = QString::fromLatin1(metaObject()->className());
                QString signalName = QString::fromLatin1(method.name());
                QString timestamp = QTime::currentTime().toString("hh:mm:ss.zzz");

                qDebug() << QString("[SIGNAL EMIT] %1::%2 at %3")
                    .arg(className, signalName, timestamp);
            }
        }

        return QObject::qt_metacall(call, id, args);
    }
};

#endif // SIGNALINTERCEPTOR_H