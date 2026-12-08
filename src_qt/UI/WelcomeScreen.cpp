#include <UI/BuildOptions.h>
#include "WelcomeScreen.h"

















namespace AL_UI
{

WelcomeScreen::WelcomeScreen(QWidget *parent) : TabDocument(parent, DOC_PROTECTION_SUPPORT)
{
    whatWindowIsThis_ = TabDocument::WELCOME;
    supportedWindows_ |= TabDocument::WELCOMEWINDOW;

    // Setup UI
    QHBoxLayout *hBoxLayout = new QHBoxLayout(this);
    hBoxLayout->SetMaximumSize;
    hBoxLayout->setSpacing(1);

    QLabel *labelLogo = new QLabel(this);
    labelLogo->setFixedSize(300, 180);
    labelLogo->setScaledContents(true);
    QPixmap logoImg(":/resources/Res/asicland_logo.png");
    logoImg.scaled(400, 240, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    labelLogo->setPixmap(logoImg);

    QVBoxLayout *vBoxLayout = new QVBoxLayout(this);
    vBoxLayout->SetMaximumSize;
    vBoxLayout->setSpacing(1);

    QLabel *labelTitle = new QLabel(this);
    labelTitle->setText("Welcome to AWorldMagic\u2122 !");
    labelTitle->setStyleSheet("font-size: 30px; font-weight: bold;");

    QLabel *labelUpdate = new QLabel(this);
    labelUpdate->setText("Update Log :");
    labelUpdate->setStyleSheet("font-weight: bold;");

//    updateLog = new QTextEdit(this);
//    updateLog->setReadOnly(true);
//    updateLog->setUndoRedoEnabled(false);
//    updateLog->setFocusPolicy(Qt::NoFocus);

    updateLog = new QTextBrowser(this);
    updateLog->setOpenLinks(false);
    updateLog->setOpenExternalLinks(false);
    updateLog->setReadOnly(true);
    updateLog->setFocusPolicy(Qt::NoFocus);

    QSizePolicy updateLogPolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    updateLog->setSizePolicy(updateLogPolicy);

    hBoxLayout->addSpacing(50);
    hBoxLayout->addLayout(vBoxLayout);
    hBoxLayout->addSpacing(20);
    hBoxLayout->addWidget(labelLogo);
    hBoxLayout->addSpacing(50);

    vBoxLayout->addWidget(labelTitle);
    vBoxLayout->addSpacing(10);
    vBoxLayout->addWidget(labelUpdate);
    vBoxLayout->addWidget(updateLog);

    setLayout(hBoxLayout);

    setObjectName("Welcome");
    setDocumentName("Welcome");

    loadFile();

    connect(updateLog, &QTextBrowser::anchorClicked, this, [](const QUrl &url) {
        QDesktopServices::openUrl(url);
    });
}



WelcomeScreen::~WelcomeScreen()
{

}



void WelcomeScreen::setProtection( bool locked )
{
    TabDocument::setProtection(locked);
}



VLNV WelcomeScreen::getIdentifyingVLNV() const
{
    return getDocumentVLNV();
}



void WelcomeScreen::refresh()
{
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

    bool locked = isProtected();

    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
    slotSetModified(false);

    TabDocument::refresh();

    setProtection(locked);

    QApplication::restoreOverrideCursor();
}



bool WelcomeScreen::save()
{
    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
    slotSetModified(false);

    return false;
}



bool WelcomeScreen::saveAs()
{
    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
    slotSetModified(false);

    return true;
}



void WelcomeScreen::loadFile()
{
    QFile file(":/resources/Res/UpdateLog.txt");
    file.open(QIODevice::ReadOnly | QIODevice::Text);

    QTextStream fileText(&file);

    QString fileTexts = fileText.readAll();

//    if (fileTexts.endsWith("\n"))
//    {
//        fileTexts.chop(1);
//    }

    QRegularExpression linkRegExp(R"(\[([^\]]+)\]<([^>]+)>)");

    QString htmlText = fileTexts;
    htmlText.replace(linkRegExp, R"(<a href="\2">\1</a>)");
    htmlText.replace("\n", "<br>");

    updateLog->setHtml(htmlText);

    file.close();
}

}; // end of 'namespace AL_UI'
