//-----------------------------------------------------------------------------
// File: AdhocPortEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2016
//
// Description:
// Editor to edit the details of an Ad hoc port in designAd-hoc editor.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Common/ConnectionEditor/AdHocBoundsModel.h>

class AdHocConnection;
class PartSelect;

class Design;
class IEditProvider;




namespace AL_UI
{
    class AdHocItem;
    class ExpressionEditor;
    class HWDesignDiagram;

    //-----------------------------------------------------------------------------
    //! Editor to edit the details of an Ad hoc port in designAd-hoc editor.
    //-----------------------------------------------------------------------------
    class AdhocPortEditor : public QWidget
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] designParameterFinder   Parameter finder for design parameters.
         *      @param [in] parent                  The parent widget.
         */
        AdhocPortEditor(QSharedPointer<AL_KactusAPI::ParameterFinder> designParameterFinder, QWidget* parent);

        /*!
         *  The destructor.
         */
        virtual ~AdhocPortEditor() = default;

        /*!
         *  Set the ad hoc port.
         *
         *      @param [in] endPoint            The selected ad hoc port.
         *      @param [in] containingDiagram   The design diagram containing the ad hoc port.
         *      @param [in] editProvider        The provider for undo commands.
         */
        void setAdhocPort(AdHocItem* endPoint, HWDesignDiagram* containingDiagram,
            QSharedPointer<IEditProvider> editProvider);

    public slots:

        /*!
         *  Hides all information in the editor.
         */
        void clear();

    private slots:

        /*!
         *  Handles the changes in tied value editor.
         */
        void onTiedValueChanged();

        /*!
         *  Handles the changes in the left bound of the tied value.
         */
        void onTiedValueLeftBoundChanged();

        /*!
         *  Handles the changes in the right bound of the tied value.
         */
        void onTiedValueRightBoundChanged();

        /*!
         *  Handles the increasing of parameter reference counts in the selected expression.
         *
         *      @param [in] expression  The selected expression.
         */
        void onIncreaseReferencesInExpression(QString const& expression);

        /*!
         *  Handles the decreasing of parameter reference counts in the selected expression.
         *
         *      @param [in] expression  The selected expression.
         */
        void onDecreaseReferencesInExpression(QString const& expression);

        /*!
         *  Handles the refreshing of ad hoc tied value editors.
         */
        void refreshEditors();

    signals:

        /*!
         *  Informs of a change in the contents.
         */
        void contentChanged();

        /*!
         *  Informs of new references made to the parameter with the selected ID.
         *
         *      @param [in] parameterID     ID of the selected parameter.
         */
        void increaseReferences(QString const& parameterID);

        /*!
         *  Informs of removing references from the parameter with the selected ID.
         *
         *      @param [in] parameterID     ID of the selected parameter.
         */
        void decreaseReferences(QString const& parameterID);

    private:

        // Disable copying.
        AdhocPortEditor(AdhocPortEditor const& rhs);
        AdhocPortEditor& operator=(AdhocPortEditor const& rhs);

        /*!
         *  Calculate the formatted value for a given expression.
         *
         *      @param [in] expression  The selected expression.
         *
         *      @return The formatted value of a given expression.
         */
        QString formattedValueFor(QString const& expression) const;

        /*!
         *  Get the tied value associated with contained ad hoc port.
         *
         *      @param [in] connectionItem  The tied value connection of the associated ad hoc port.
         *
         *      @return The tied value of the ad hoc port.
         */
        QString getTiedValue(QSharedPointer<AL_IPXACTModels::AdHocConnection> connectionItem) const;

        /*!
         *  Get the ad hoc connection containing this ad hoc ports tied value.
         *
         *      @return The selected ad hoc connection, or an empty pointer if no connection was found.
         */
        QSharedPointer<AL_IPXACTModels::AdHocConnection> getTiedConnection() const;

        QString getInstanceName() const;

        /*!
         *  Create a tie off change command.
         *
         *      @param [in] newTiedValue    The new tie off value.
         */
        void createTieOffChangeCommand(QString const& newTiedValue);

        /*!
         *  Calculate the tie off value.
         *
         *      @param [in] tieOffValue     The selected tie off value.
         *
         *      @return The calculated tie off value.
         */
        QString getParsedTieOffValue(QString const& tieOffValue) const;

        /*!
         *  Set a tool tip for the tied value editor.
         *
         *      @param [in] tiedValue   The new tied value.
         */
        void setTiedValueEditorToolTip(QString const& tiedValue);

        /*!
         *  Update the bounds of the tied value connection.
         *
         *      @param [in] portPartSelect  Part select of the referenced port.
         */
        void updateTiedValueBounds(QSharedPointer<AL_IPXACTModels::PartSelect> portPartSelect);

        /*!
         *  Get the part select of the referenced port.
         *
         *      @param [in] adHocConnection     Connection containing the ad hoc item.
         *
         *      @return The part select of the referenced port.
         */
        QSharedPointer<AL_IPXACTModels::PartSelect> getEndPointPartSelect(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection) const;

        /*!
         *  Create a change command for the tie off bounds.
         *
         *      @param [in] newLeftBound    New value for the left bound of the tied value.
         *      @param [in] newRightBound   New value for the right bounds of the tied value.
         */
        void createTieOffBoundsChangeCommand(QString const& newLeftBound, QString const& newRightBound);

        /*!
         *  Check if the new tie off bounds values differ from the current values.
         *
         *      @param [in] newLeftBound    New tie off left bound.
         *      @param [in] newRightBound   New tie off right bound.
         *      @param [in] connection      The selected ad hoc connection.
         *
         *      @return True, if the tie off values have changed, false otherwise.
         */
        bool tieOffBoundsHaveChanged(QString const& newLeftBound, QString const& newRightBound,
            QSharedPointer<AL_IPXACTModels::AdHocConnection> connection) const;

        /*!
         *  Change the signal block status of the expression editors.
         *
         *      @param [in] block   New block status for the expression editor signals.
         */
        void blockExpressionEditorSignals(bool block);

        /*!
         *  Setup the layout.
         */
        void setupLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The used expression parser.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! Used to format the referenced parameter UUIDs to parameter names.
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter_;

        //! Label containing the name of the ad hoc port.
        QLabel* portName_;

        //! Label containing the direction of the ad hoc port.
        QLabel* portDirection_;

        //! Label containing the left bound value of the ad hoc port.
        QLabel* leftBoundValue_;

        //! Label containing the right bound value of the ad hoc port.
        QLabel* rightBoundValue_;

        //! Expression editor for the tied value.
        ExpressionEditor* tiedValueEditor_;

        //! The selected ad hoc port item.
        AdHocItem* containedPortItem_;

        //! The currently used provider for undo commands.
        QSharedPointer<IEditProvider> editProvider_;

        //! The design diagram containing the ad hoc port item.
        HWDesignDiagram* designDiagram_;

        //! Editor for the left bound value of the tied value.
        ExpressionEditor* tiedValueLeftBoundEditor_;

        //! Editor for the right bound value of the tied value.
        ExpressionEditor* tiedValueRightBoundEditor_;

        //! The used design parameter finder.
        QSharedPointer<AL_KactusAPI::ParameterFinder> designParameterFinder_;
    };

}; // end of 'namespace AL_UI'

