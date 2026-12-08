#pragma once






namespace AL_UI
{

class WorkingIndicator : public QLabel
{
    Q_OBJECT

public:
    explicit WorkingIndicator(QObject *parent = 0);

private:
    QImage image;
    QTimer *timer;

    int duration;
    int step;
    int maxSteps;

    QColor colorA;
    QColor colorB;
    QColor colorC;

signals:

public slots:

private slots:
    void updateColor();
};

}; // end of 'namespace AL_UI'

