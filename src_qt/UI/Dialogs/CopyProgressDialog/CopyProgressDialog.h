#pragma once



namespace AL_UI
{

    class CopyProgressDialog : public QProgressDialog
{
    Q_OBJECT

public:
    explicit CopyProgressDialog(QWidget *parent = Q_NULLPTR, Qt::WindowFlags flags = Qt::WindowFlags());
    CopyProgressDialog(const QString &labelText, const QString &cancelButtonText,
                    int minimum, int maximum, QWidget *parent = Q_NULLPTR,
                    Qt::WindowFlags flags = Qt::WindowFlags());
    ~CopyProgressDialog();

    bool copyFileWithProgress(const QString &sourcePath, const QString &destinationPath);
    bool copyDirectoryWithProgress(const QString &sourcePath, const QString &destinationPath);
};

}; // end of 'namespace AL_UI'

