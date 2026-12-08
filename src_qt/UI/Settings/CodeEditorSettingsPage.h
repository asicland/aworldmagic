//-----------------------------------------------------------------------------
// File: CodeEditorSettingsPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 14.6.2011
//
// Description:
// Code editor settings property page.
//-----------------------------------------------------------------------------

#pragma once

#include "SettingsPage.h"
#include <UI/Widgets/colorBox/ColorBox.h>
#include <UI/Widgets/assistedTextEdit/HighlightStyleDesc.h>

#if LANGUAGEHIGHLIGHTER_SUPPORT_20240103 == 1
#include <Plugins/common/LanguageHighlighter.h>
#endif

// Changed: 02.09.2026 — Use AL_UI2 so this page inherits SettingsPage/PropertyPageView
// (those types live in AL_UI2; AL_UI left SettingsPage incomplete on Linux).
namespace AL_UI2
{

//-----------------------------------------------------------------------------
//! CodeEditorSettingsPage class.
//-----------------------------------------------------------------------------
class CodeEditorSettingsPage : public SettingsPage
{
    Q_OBJECT

public:
    /*!
     *  Constructor.
     *
     *      @param [in/out] settings The settings store.
     */
    CodeEditorSettingsPage(QSettings& settings);

    /*!
     *  Destructor.
     */
    virtual ~CodeEditorSettingsPage() = default;

    // Disable copying.
    CodeEditorSettingsPage(CodeEditorSettingsPage const& rhs) = delete;

    CodeEditorSettingsPage& operator=(CodeEditorSettingsPage const& rhs) = delete;

    /*!
     *  Validates the contents of the page thoroughly.
     *
     *      @return True, if the contents are valid. False, if they are invalid.
     *
     *      @remarks Showing message boxes for errors is allowed.
     */
    virtual bool validate()  override final;

    /*!
     *  Applies the changes that were done in the page.
     */
    virtual void apply()  override final;

public slots:
    //! Requests the user to select a color.
    void selectColor();

    /*!
     *  Called when a different highlight style is selected from the list box.
     */
    void onSelectStyle(QListWidgetItem* cur, QListWidgetItem* prev);

    /*!
     *  Updates the highlight sample.
     */
    void updateSample();

private:
    
    //! Sets the page layout.
    void setupLayout();

    /*!
     *  Loads the current settings.
     */
    void loadSettings();

    enum
    {
        MIN_FONT_SIZE = 6,
        MAX_FONT_SIZE = 24
    };

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! Indent width edit.
    QLineEdit* indentWidthEdit_;

    //! Indentation style radio buttons.
    QRadioButton* indentStyleRadioButtons_[2];

    //! Font combobox.
    QFontComboBox* fontCombo_;

    //! Font size combobox.
    QComboBox* fontSizeCombo_;

    //! Highlight type listbox.
    QListWidget* highlightTypeList_;

    // Changed: 02.09.2026 — Qualify ColorBox with AL_UI after moving this page to AL_UI2.
    //! Color box for showing the currently selected color.
    AL_UI::ColorBox* colorBox_;

    //! Check box for bold style.
    QCheckBox* boldCheckBox_;

    //! Check box for italic style.
    QCheckBox* italicCheckBox_;

    // Changed: 02.09.2026 — Qualify ColorBox with AL_UI after moving this page to AL_UI2.
    //! Color box for showing a sample of the highlighted text.
    AL_UI::ColorBox* previewBox_;

#if LANGUAGEHIGHLIGHTER_SUPPORT_20240103 == 1
    // Changed: 02.09.2026 — Qualify HighlightStyleDesc with AL_UI after moving this page to AL_UI2.
    //! The current (non-saved) highlight styles.
    AL_UI::HighlightStyleDesc styles_[LanguageHighlighter::STYLE_COUNT];
#endif
};

}; // end of 'namespace AL_UI2'

//-----------------------------------------------------------------------------

