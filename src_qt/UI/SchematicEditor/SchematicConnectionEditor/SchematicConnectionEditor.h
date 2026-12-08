#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionRecord.h>



namespace AL_UI
{
    class AL_UI_EXPORT SchematicConnectionEditor : public QWidget
    {
        Q_OBJECT

    public:
        explicit SchematicConnectionEditor(QWidget* parent = nullptr);

        void setConnection(const SchematicConnectionRecord& connectionRecord);
        void clearConnection();

        QString connectionId() const;

    private:
        void setupUi();
        void updateUi();

        QString endpointDescription(const SchematicEndpointIdentity& endpoint) const;
        QString endpointModeText(SchematicEndpointIdentity::Mode mode) const;
        QString endpointDirectionText(SchematicEndpointIdentity::Direction direction) const;
        QString endpointOwnerTypeText(SchematicEndpointIdentity::OwnerBlockType ownerType) const;

    private:
        SchematicConnectionRecord connectionRecord_;

        QString connectionId_;

        QLabel* titleLabel_;
        QLabel* connectionIdLabel_;

        QLabel* sourceComponentLabel_;
        QLabel* sourceInterfaceLabel_;
        QLabel* sourceEndpointLabel_;

        QLabel* targetComponentLabel_;
        QLabel* targetInterfaceLabel_;
        QLabel* targetEndpointLabel_;

        QLabel* connectionKindLabel_;

        QLabel* validationLabel_;

        QPushButton* closeButton_;

    signals:
        void closeRequested();

    private slots:
        void onCloseClicked();
    };
}
