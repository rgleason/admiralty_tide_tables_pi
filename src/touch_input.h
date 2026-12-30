// A date and the name of a port, large enough for a finger. Android's own date
// field and drop-down button are too small to hit, and its calendar has no X.
// The date is used on all systems, with OpenCPN's font and colours only on
// Android. They have the functions of wxDatePickerCtrl and wxComboBox that the plugin
// uses, and send the same events.

#ifndef TOUCH_INPUT_H
#define TOUCH_INPUT_H

#include "android_dialog.h"

#include <wx/datetime.h>

// A button with an arrow, or with a text, that the plugin draws itself
class TouchButton : public android_dialog::TouchControl
{
public:
    enum Arrow { NO_ARROW, LEFT, RIGHT, DOWN };

    TouchButton( wxWindow* parent, Arrow arrow, std::function<void()> tapped );
    void SetText( const wxString& text );
    void SetUsable( bool usable );
    bool AcceptsFocus() const override;

private:
    void OnPaint( wxPaintEvent& event );

    Arrow m_arrow;
    wxString m_text;
    bool m_usable;
};

// The day before, the date, which opens a calendar, and the day after
class TouchDate : public android_dialog::TouchControl
{
public:
    explicit TouchDate( wxWindow* parent );
    wxDateTime GetValue() const { return m_date; }
    void SetValue( const wxDateTime& date );    // sends no event

private:
    void Choose();
    void Change( const wxDateTime& date );      // sends wxEVT_DATE_CHANGED

    wxDateTime m_date;
    TouchButton* m_button;
};

#ifdef OWN_TITLE_ROW
// A name that can be typed, and a button that opens the list of known ones.
// Sends wxEVT_TEXT.
class PortBox : public android_dialog::TouchControl
{
public:
    explicit PortBox( wxWindow* parent );
    wxString GetValue() const { return m_text->GetValue(); }
    void SetValue( const wxString& text ) { m_text->SetValue( text ); }
    void ChangeValue( const wxString& text ) { m_text->ChangeValue( text ); }
    void SetFocus() { m_text->SetFocus(); }
    void Clear();                               // the list, not the name
    void Append( const wxArrayString& names );

private:
    void Choose();

    wxTextCtrl* m_text;
    TouchButton* m_button;
    wxArrayString m_names;
};
#endif

// A calendar in a window of its own. Returns an invalid date if it is closed
// without choosing a day.
class CalendarDialog : public wxDialog
{
public:
    CalendarDialog( wxWindow* parent, const wxDateTime& date );
    wxDateTime GetDate() const { return m_chosen; }

private:
    class Days;

    void ShowMonth( int months );   // so many later
    void Chosen( const wxDateTime& date );

    wxDateTime m_date, m_month, m_chosen;
    wxStaticText* m_title;
    Days* m_days;
};

#endif // TOUCH_INPUT_H
