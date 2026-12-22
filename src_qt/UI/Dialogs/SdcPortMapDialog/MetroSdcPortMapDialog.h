#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Sim/Header.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class QCheckBox;
class QComboBox;
class QFormLayout;
class QLineEdit;
class QTabWidget;

namespace AL_IPXACTModels
{
class ComponentInstance;
}

namespace AL_UI2
{

// Changed: 12.12.2026 — RST_SYNC_FF_OBJ and IDEAL_NET_OBJ tabs mark this physical pin.
// Changed: 11.12.2026 — Clock tab edits the shared pin name. The other tabs do not edit a clock name.
/*!
 * Metro card for one Interface Editor port-map SDC row.
 * Added: 10.12.2026
 *
 * The top lines show the design component instance name, logical port, and
 * physical port. Each tab is one SDC table. Enable turns that table's fields
 * on. The card shows the facade passed in. OK returns that same facade when
 * the edited fields are unchanged, and a new facade when they change. Cancel
 * returns null.
 */
class AL_UI2_EXPORT MetroSdcPortMapDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    // Changed: 10.12.2026 — Take the stored facade so the card can show it.
    /*!
     * Build the read-only port identity and the SDC tabs.
     * Added: 10.12.2026
     *
     * @param [in] parent Unused. Exec() parents the card on the Metro host.
     * @param [in] settings Affirmative and negative button captions.
     * @param [in] componentInstance Design ipxact:componentInstance, or null.
     * @param [in] logicalPort Logical name cell text, including a range.
     * @param [in] physicalPort Physical name cell text, including a range.
     * @param [in] current Stored SDC rows for this port map. Null rows stay disabled.
     */
    MetroSdcPortMapDialog(
        QWidget* parent,
        MetroDialogSettings const& settings,
        AL_IPXACTModels::ComponentInstance* componentInstance,
        QString const& logicalPort,
        QString const& physicalPort,
        QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& current);

    /*!
     * Releases the stored facade after the card closes.
     * Added: 10.12.2026
     */
    ~MetroSdcPortMapDialog() override;

    // Changed: 10.12.2026 — Accept the stored facade and return it when the card is unchanged.
    // Changed: 10.12.2026 — Return the SDC property Facade. Cancel returns null.
    /*!
     * Modal SDC port-map card.
     * Added: 10.12.2026
     *
     * OK logs enabled tab fields. Unchanged edited fields return current.
     * A changed card returns a new Facade. Cancel returns null.
     *
     * @param [in] owner Parent window.
     * @param [in] componentInstance Design ipxact:componentInstance, or null.
     * @param [in] logicalPort Logical name cell text, including a range.
     * @param [in] physicalPort Physical name cell text, including a range.
     * @param [in] current Stored SDC rows for this port map.
     * @return current when OK did not edit the fields. A new Facade when OK changed them. Null on Cancel or Esc.
     */
    static QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> Exec(
        QWidget* owner,
        AL_IPXACTModels::ComponentInstance* componentInstance,
        QString const& logicalPort,
        QString const& physicalPort,
        QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& current);

    /*!
     * True when OK closed the card.
     * Added: 10.12.2026
     */
    bool Accepted() const { return _Accepted; }

protected:
    void OnAffirmative() override;
    void OnCancel() override;

private:
    /*!
     * Read-only identity, five Enable tabs, and OK/Cancel.
     * Added: 10.12.2026
     */
    void SetupForm();

    /*!
     * Add one tab whose fields stay disabled until Enable is checked.
     * Added: 10.12.2026
     *
     * @param [in] tabs Tab widget that receives the page.
     * @param [in] title Tab caption.
     * @param [out] enableBox Enable checkbox created for the page.
     * @return Form layout for the page fields.
     */
    QFormLayout* AddEnabledTab(QTabWidget* tabs, QString const& title, QCheckBox*& enableBox);

    /*!
     * Build the SDC rows from the enabled tabs.
     * Added: 10.12.2026
     *
     * A tab whose Enable is unchecked is stored as null. Object_instance_hier
     * and busRef stay empty because this card does not edit them.
     *
     * @return Facade that holds the row pointers.
     */
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> BuildFacade() const;

    /*!
     * Check Enable and fill fields for each stored row.
     * Added: 10.12.2026
     *
     * A null row leaves that tab disabled and empty. objectInstanceHier and
     * busRef are not shown.
     */
    void ApplyCurrent();

    /*!
     * Compare the card fields with the stored facade.
     * Added: 10.12.2026
     *
     * Enable and the edited fields are compared. objectInstanceHier and busRef
     * are ignored because this card does not edit them.
     *
     * @param [in] built Facade built from the current card fields.
     * @return True when every tab still matches the stored facade.
     */
    bool SameEditedFields(QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& built) const;

    //! Stored facade passed into the card. Returned again when the fields are unchanged. Added: 10.12.2026
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> _Current;

    //! Design instance name shown read-only. Empty when componentInstance is null. Added: 10.12.2026
    QString _InstanceName;
    //! Logical port cell text. Added: 10.12.2026
    QString _LogicalPort;
    //! Physical port cell text. Added: 10.12.2026
    QString _PhysicalPort;

    //! Shared SDC clock name. This tab has no Enable. Added: 11.12.2026
    QLineEdit* _ClockName;

    //! CLK_IN_INFO enable. Added: 10.12.2026
    QCheckBox* _ClkInEnable;
    //! CLK_IN_INFO object type. Added: 10.12.2026
    QComboBox* _ClkInObjectType;
    //! CLK_IN_INFO frequency in MHz. Added: 10.12.2026
    QLineEdit* _ClkInFreq;

    //! CMU_DIV_INFO enable. Added: 10.12.2026
    QCheckBox* _CmuDivEnable;
    //! CMU_DIV_INFO source index. Added: 10.12.2026
    QLineEdit* _CmuDivSourceIdx;
    //! CMU_DIV_INFO divide value. Added: 10.12.2026
    QLineEdit* _CmuDivDivide;

    //! CMU_DIV_SRC_INFO enable. Added: 10.12.2026
    QCheckBox* _CmuDivSrcEnable;
    //! CMU_DIV_SRC_INFO object type. Added: 10.12.2026
    QComboBox* _CmuDivSrcObjectType;

    //! CMU_OUT_INFO enable. Added: 10.12.2026
    QCheckBox* _CmuOutEnable;
    //! CMU_OUT_INFO source index. Added: 10.12.2026
    QLineEdit* _CmuOutSourceIdx;

    //! CMU_OUT_SRC_INFO enable. Added: 10.12.2026
    QCheckBox* _CmuOutSrcEnable;
    //! CMU_OUT_SRC_INFO object type. Added: 10.12.2026
    QComboBox* _CmuOutSrcObjectType;

    //! RST_SYNC_FF_OBJ enable. Added: 12.12.2026
    QCheckBox* _RstSyncEnable;

    //! IDEAL_NET_OBJ enable. Added: 12.12.2026
    QCheckBox* _IdealNetEnable;
    //! IDEAL_NET_OBJ object type. Added: 12.12.2026
    QComboBox* _IdealNetObjectType;

    //! True after OK. Added: 10.12.2026
    bool _Accepted;
};

}
