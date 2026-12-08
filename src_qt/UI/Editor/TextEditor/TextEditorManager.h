#pragma once





class TextEditorManager : public QObject
{
    Q_OBJECT

public:
    static TextEditorManager& getInstance()
    {
        static TextEditorManager instance; // Guaranteed to be destroyed, instantiated on first use.
        return instance;
    }

    //! The destructor.
    ~TextEditorManager() = default;

    QList<QStringList> syntaxChecker(QString fileExtension);

private:
    TextEditorManager();

signals:
};

