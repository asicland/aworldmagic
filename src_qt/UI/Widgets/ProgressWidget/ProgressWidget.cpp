#include <UI/BuildOptions.h>


#include <Thread/copythread.h>

#include "ProgressWidget.h"

namespace AL_UI
{

    ProgressWidget::ProgressWidget(QWidget *parent) : QWidget(parent)
    {
        QVBoxLayout *layout = new QVBoxLayout(this);

    //    m_sourceLabel = new QLabel("소스 경로:", this);
    //    layout->addWidget(m_sourceLabel);

    //    m_sourcePathLabel = new QLabel(this);
    //    layout->addWidget(m_sourcePathLabel);

    //    m_destinationLabel = new QLabel("목적지 경로:", this);
    //    layout->addWidget(m_destinationLabel);

    //    m_destinationPathLabel = new QLabel(this);
    //    layout->addWidget(m_destinationPathLabel);

    //    m_startButton = new QPushButton("복사 시작", this);
    //    layout->addWidget(m_startButton);

        m_progressBar = new QProgressBar(this);
        layout->addWidget(m_progressBar);

        setLayout(layout);
    }
    
    void ProgressWidget::updateProgress(int value)
    {
        m_progressBar->setValue(value);
    }

    void ProgressWidget::closeWidget()
    {
        close();
    }

}; // end of 'namespace AL_UI'
