#pragma once



#include <UI/BuildOptionsH.h>

//#include <IPXACTModels/common/ConfigurableVLNVReference.h>



class Component;
class ComponentInstance;
class ConfigurableVLNVReference;
class Parameter;



namespace AL_UI
{
    class AL_UI_EXPORT SchematicComponentInstanceEditor : public QWidget
    {
        Q_OBJECT

    public:
        explicit SchematicComponentInstanceEditor(QWidget* parent = nullptr);

        void setComponentInstance(
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance,
            QSharedPointer<const AL_IPXACTModels::Component> component);

        void clearComponentInstance();

        QString componentInstanceId() const;

    private:
        void setupUi();
        void updateUi();

        void rebuildParameterTable();
        void rebuildParameterNameMap();

        QString valueForParameter(const QSharedPointer<AL_IPXACTModels::Parameter>& parameter) const;
        QString displayParameterName(const QSharedPointer<AL_IPXACTModels::Parameter>& parameter) const;
        QString displayParameterValue(const QString& value) const;
        QString modelParameterValue(const QString& displayValue) const;

        QString parameterIdForRow(int row) const;

        bool setParameterValue(const QString& parameterId, const QString& value);
        void markParameterRowModified(int row, bool modified);

    private:
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance_;
        QSharedPointer<const AL_IPXACTModels::Component> component_;

        QString componentInstanceId_;

        QLabel* titleLabel_;
        QLabel* instanceIdLabel_;
        QLineEdit* instanceNameEdit_;

        QTableWidget* parameterTable_;

        QPushButton* closeButton_;

        bool updatingParameterTable_;

        QHash<QString, QString> parameterNamesByValueId_;
        QHash<QString, QString> parameterValueIdsByName_;

    signals:
        void componentInstanceParameterChanged(const QString& componentInstanceId, const QString& parameterId, const QString& value);

        void closeRequested();

    private slots:
        void onParameterItemChanged(QTableWidgetItem* item);

        void onCloseClicked();
    };
}