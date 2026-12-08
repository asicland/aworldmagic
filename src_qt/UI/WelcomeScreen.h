#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Widgets/TabDocument/TabDocument.h>

namespace AL_UI
{

    class AL_UI_EXPORT WelcomeScreen : public TabDocument
    {
        Q_OBJECT

    public:
        WelcomeScreen(QWidget *parent);

        ~WelcomeScreen();

        virtual VLNV getIdentifyingVLNV() const;
        virtual void refresh();

    private:
    //    QTextEdit *updateLog;
        QTextBrowser* updateLog;

        void loadFile();

    signals:

    public slots:
        virtual bool save();
        virtual bool saveAs();
        virtual void setProtection(bool locked);
    };

}; // end of 'namespace AL_UI'


