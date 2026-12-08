#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include "SynthesisDialog.h"

namespace AL_UI
{

    SynthesisDialog::SynthesisDialog(QWidget *parent)
        : QDialog{parent}
    //      isDragging(false),
    //      isDraggable(false)
    {
        setMinimumWidth(600);
        setWindowTitle("AWorld Magic Synthesis");

    //    setWindowFlags(windowFlags() | Qt::CustomizeWindowHint | Qt::MSWindowsFixedSizeDialogHint);
    //    setWindowFlags(windowFlags() | Qt::MSWindowsFixedSizeDialogHint);

    //    setWindowFlags(Qt::Tool | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);

        setWindowFlags(Qt::Tool);

    //    setWindowFlags(Qt::Tool |Qt::WindowStaysOnTopHint | Qt::CustomizeWindowHint);

    //    Set the stylesheet to modify appearance
        this->setStyleSheet(
            "QDialog { background-color: white; }"
            "QPushButton { background-color: #E5E5E5; }"
            "QLineEdit, QTextEdit { background-color: white; border: 1px solid #ccc; }"
            "QLabel { background-color: transparent; }"
        );

        this->setAutoFillBackground(true);

    #ifdef __AL_AWM_MODIFY__
        setprjPath_ = AwmProperties::Inst()->Project_Default()->Dir();
    #else
        setprjPath_ = SettingManager::getDefaultProjectLocation();
    #endif

        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        mainLayout->addSpacing(20);

        QFont font1;
        font1.setPointSize(20);
        font1.setBold(true);

        titlelbl_ = new QLabel("Synthesis", this);
        titlelbl_->setFont(font1);
        titlelbl_->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        titlelbl_->setContentsMargins(30, 0, 0, 0);

        mainLayout->addWidget(titlelbl_);

    //    Progresslbl = new QLabel("", this);
    //    Progresslbl->setFont(font1);
    //    Progresslbl->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    //    Progresslbl->setContentsMargins(30, 0, 0, 0);

    //    mainLayout->addWidget(Progresslbl);

    //    mainLayout->addSpacing(20);

             // 기본 폰트 설정
        QFont baseFont;
        baseFont.setPointSize(10);
        baseFont.setBold(true);

        QString borderStyle = "border: 1px solid black;";

        // Vendor
        QLabel *vendorLabel = new QLabel("Vendor", this);
        vendorLabel->setFont(baseFont);
        vendorLabel->setContentsMargins(0, 0, 0, 0);

        vendorTxt = new QLineEdit(this);
        vendorTxt->setFixedSize(350, 20);
        vendorTxt->setAlignment(Qt::AlignLeft);
        vendorTxt->setStyleSheet(borderStyle);

        QHBoxLayout *vendorLayout = new QHBoxLayout();
        vendorLayout->addWidget(vendorLabel);
        vendorLayout->addWidget(vendorTxt);

        // Library
        QLabel *libLabel = new QLabel("Library", this);
        libLabel->setFont(baseFont);
        libLabel->setContentsMargins(0, 0, 0, 0);

        libTxt = new QLineEdit(this);
        libTxt->setFixedSize(350, 20);
        libTxt->setAlignment(Qt::AlignLeft);
        libTxt->setStyleSheet(borderStyle);

        QHBoxLayout *libLayout = new QHBoxLayout();
        libLayout->addWidget(libLabel);
        libLayout->addWidget(libTxt);

        // Name
        QLabel *nameLabel = new QLabel("Name", this);
        nameLabel->setFont(baseFont);
        nameLabel->setContentsMargins(0, 0, 0, 0);

        nameTxt = new QLineEdit(this);
        nameTxt->setFixedSize(350, 20);
        nameTxt->setAlignment(Qt::AlignLeft);
        nameTxt->setStyleSheet(borderStyle);

        QHBoxLayout *nameLayout = new QHBoxLayout();
        nameLayout->addWidget(nameLabel);
        nameLayout->addWidget(nameTxt);

        // Version
        QLabel *versionLabel = new QLabel("Version", this);
        versionLabel->setFont(baseFont);
        versionLabel->setContentsMargins(0, 0, 0, 0);

        versionTxt = new QLineEdit(this);
        versionTxt->setFixedSize(350, 20);
        versionTxt->setAlignment(Qt::AlignLeft);
        versionTxt->setStyleSheet(borderStyle);

        QHBoxLayout *versionLayout = new QHBoxLayout();
        versionLayout->addWidget(versionLabel);
        versionLayout->addWidget(versionTxt);

        // Setup VLNV Layout
        QVBoxLayout *vlnvVLayout = new QVBoxLayout();
        vlnvVLayout->addLayout(vendorLayout);
        vlnvVLayout->addLayout(libLayout);
        vlnvVLayout->addLayout(nameLayout);
        vlnvVLayout->addLayout(versionLayout);

        QHBoxLayout *vlnvHLayout = new QHBoxLayout();
        vlnvHLayout->addStretch();
        vlnvHLayout->addLayout(vlnvVLayout);
        vlnvHLayout->addStretch();

        mainLayout->addLayout(vlnvHLayout);

        ProgressBar = new QProgressBar(this);
        ProgressBar->setRange(0, 100);
        ProgressBar->setValue(0);
        ProgressBar->setTextVisible(true);

        mainLayout->addWidget(ProgressBar);

        // Buttons
        pythonScriptRunButton = new QPushButton("Run", this);
        pythonScriptRunButton->setFixedSize(150, 25);

        closeButton = new QPushButton("Close", this);
        closeButton->setFixedSize(150, 25);

            // 버튼 배치 레이아웃 생성
        QHBoxLayout *btnsLayout = new QHBoxLayout();
        btnsLayout->addStretch(1);
        btnsLayout->addWidget(pythonScriptRunButton);
        btnsLayout->addWidget(closeButton);

        mainLayout->addSpacing(30);
        mainLayout->addLayout(btnsLayout);

        connect(pythonScriptRunButton, &QPushButton::clicked, this, &SynthesisDialog::OnPythonScriptRunClicked);
        connect(closeButton, &QPushButton::clicked, this, &SynthesisDialog::Destroy);
    }



    //-----------------------------------------------------------------------------
    // Function: pythonOutputReader : Read Python Output
    //-----------------------------------------------------------------------------
    QString SynthesisDialog::pythonOutputReader(QProcess *process)
    {
        while (process->canReadLine())
        {
            QString output = process->readLine();

            QString outputTrimmed = output.replace("\n", "");

            if (outputTrimmed != "")
            {
                emit undefinedMessage(outputTrimmed);

                return outputTrimmed;
            }
        }

        return "";
    }



    //-----------------------------------------------------------------------------
    // Function: checkPythonIsRunning : Check Python is running
    //-----------------------------------------------------------------------------
    void SynthesisDialog::checkPythonIsRunning(QProcess::ExitStatus exitStatus)
    {
        while (exitStatus == QProcess::NormalExit)
        {
            if (exitStatus == QProcess::NormalExit)
            {
                this->deleteLater();
                break;
            }
        }
    }



    void SynthesisDialog::startProcess()
    {
        emit inputMessage("runsynth " + vendorTxt->text() + " " + libTxt->text() + " " + nameTxt->text() + " " + versionTxt->text());

        emit noticeMessage("[ SYSTEM ] | Synthesis | Start Synthesis Sequence.");

        QStringList prcs_1;
        prcs_1.append("echo \"[ SYSTEM ] | Simulation | Initializing Simulation.\"");

        QStringList awshParam;
        awshParam.append("source " + setprjPath_ + "/setprj");

        QStringList prcs_2;
        prcs_2.append("echo \"[ SYSTEM ] | Simulation | Setting up Simulation Env.\"");

        QString vender = vendorTxt->text();
        QString lib = libTxt->text();
        QString name = nameTxt->text();
        QString ver = versionTxt->text();

    //    QStringList scriptParam;
    //    scriptParam.append(setprjPath_ + "/bin/awsh python -u ");

    //    QStringList prcs_3;
    //    prcs_3.append("echo \"[ SYSTEM ] | Simulation | Running regress.\"");

    //    QStringList moveRegressParam;
    //    moveRegressParam.append("cd " + setprjPath_ + "/env/simulation/regress/");

    //    QStringList regressParam;
    //    regressParam.append(setprjPath_ + "/bin/awsh make regress");

        QStringList mergeParam;
        mergeParam.append(prcs_1);
        mergeParam.append(awshParam);
        mergeParam.append(prcs_2);
    //    mergeParam.append(scriptParam.join(" "));
    //    mergeParam.append(prcs_3);
    //    mergeParam.append(moveRegressParam);
    //    mergeParam.append(regressParam);

        QStringList runParam;
        runParam << "-c";
        runParam << mergeParam.join("; ");

        QCoreApplication::processEvents();
        setprjProcess.setWorkingDirectory(setprjPath_);
        setprjProcess.setProcessChannelMode(QProcess::MergedChannels);
        setprjProcess.start("csh", runParam);

        QObject::connect(&setprjProcess, &QProcess::readyReadStandardOutput, [=]() {
            QString outputString = pythonOutputReader(&setprjProcess);

            if (prcs_1.join("").contains(outputString.trimmed())) {
                ProgressBar->setValue(5);
            }

            if (prcs_2.join("").contains(outputString.trimmed())) {
                ProgressBar->setValue(30);
            }

    //        if (prcs_3.join("").contains(outputString.trimmed())) {
    //            ProgressBar->setValue(70);
    //        }
        });

        QObject::connect(&setprjProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), [=](int exitCode, QProcess::ExitStatus exitStatus) {
            checkPythonIsRunning(exitStatus);
        });
    }



    void SynthesisDialog::mousePressEvent(QMouseEvent *event)
    {
    //    if (event->y() < titleBarHeight) {
    //        // Ignore the event to prevent dragging
    //        event->ignore();
    //    } else {
    //        // Process the event normally for other regions of the window
    //        QDialog::mousePressEvent(event);
    //    }

    //    if (event->button() == Qt::LeftButton && isDraggable) {
    //        // Record the initial position when the left mouse button is pressed
    //        startPosition = event->globalPos();
    //        isDragging = true;
    //    }
    }



    void SynthesisDialog::mouseMoveEvent(QMouseEvent *event)
    {
        // Check if the mouse move event occurs in the title bar region
    //           if (1event->buttons() & Qt::LeftButton && event->y() < titleBarHeight) {
    //               // Ignore the event to prevent dragging
    //               event->ignore();
    //           } else {
    //               // Process the event normally for other regions of the window
    //               QDialog::mouseMoveEvent(event);
    //           }

    //    if (isDragging) {
    //          // Ignore mouse move events if dragging is in progress
    //          int deltaX = event->globalX() - startPosition.x();
    //          int deltaY = event->globalY() - startPosition.y();
    //          move(x() + deltaX, y() + deltaY);
    //          startPosition = event->globalPos();
    //      }
    }



    void SynthesisDialog::mouseReleaseEvent(QMouseEvent *event)
    {
    //    if (event->button() == Qt::LeftButton) {
    //        // Stop dragging when the left mouse button is released
    //        isDragging = false;
    //    }
    }



    void SynthesisDialog::OnPythonScriptRunClicked()
    {
        pythonScriptRunButton->setEnabled(false);
        closeButton->setEnabled(false);
        vendorTxt->setEnabled(false);
        libTxt->setEnabled(false);
        nameTxt->setEnabled(false);
        versionTxt->setEnabled(false);

        startProcess();

    //    Progresslbl->setText("Running");
    //    pythonScriptRunButton->setEnabled(true);
    //    closeButton->setEnabled(true);

    //    this->deleteLater();
    }



    void SynthesisDialog::outputProcess(QProcess* process)
    {
        //---------- Output Log --------
        QByteArray output = process->readAllStandardOutput();
        // QByteArray를 QString로 변환
        QString outputStr = QString::fromUtf8(output);
            // 줄바꿈 문자를 기준으로 문자열 분리하여 QStringList에 담기
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))		
        QStringList stringList = outputStr.split("\n", Qt::SkipEmptyParts);
    #else
        QStringList stringList = outputStr.split("\n", QString::SkipEmptyParts);
    #endif	
        // QStringList를 QList<QString>로 변환 (사실상 QStringList 자체가 QList<QString>의 서브 클래스이므로 필요에 따라 이 변환을 생략할 수 있습.)
        QList<QString> outputList = stringList;

        // 출력 결과 확인
        for (const QString &line : outputList) {
            emit undefinedMessage(line);
        }

        QByteArray errorOutput =  process->readAllStandardError();

#if (QT_VERSION >= QT_VERSION_CHECK(6, 8, 0))
        if (errorOutput.length() > 0)
#else
        if (errorOutput.count()>0)
#endif
        {
            // QByteArray를 QString로 변환
            outputStr = QString::fromUtf8(errorOutput);
            // 줄바꿈 문자를 기준으로 문자열 분리하여 QStringList에 담기
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))		
            stringList = outputStr.split("\n", Qt::SkipEmptyParts);
    #else
            stringList = outputStr.split("\n", QString::SkipEmptyParts);
    #endif			
            // QStringList를 QList<QString>로 변환 (사실상 QStringList 자체가 QList<QString>의 서브 클래스이므로 필요에 따라 이 변환을 생략할 수 있습니다.)
            outputList = stringList;

            // 출력 결과 확인
            for (const QString &line : outputList) {
                emit errorMessage(line);
            }
        }
    }



    void SynthesisDialog::Destroy()
    {
        this->close();
        delete this;
    }

}; // end of 'namespace AL_UI'