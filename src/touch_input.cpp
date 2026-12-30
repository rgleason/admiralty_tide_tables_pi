// Date and port name for a finger: see touch_input.h

#include "touch_input.h"

#include <wx/dateevt.h>

#include "ocpn_plugin.h"

using namespace android_dialog;

#ifdef OWN_TITLE_ROW
// Android: OpenCPN's dialog font and colours
static void SetDialogFont( wxDC& dc, wxWindow* )
{
    const wxFont* font = GetOCPNScaledFont_PlugIn( "Dialog", 0 );
    if ( font && font->IsOk() ) dc.SetFont( *font );
}
static int Line( const wxWindow* ) { return LineHeight(); }
static wxSize Extent( wxWindow*, const wxString& text ) { return TextSize( text ); }
static Colours ColoursOf( wxWindow* ) { return OpenCPNColours(); }
#else
// Other systems: those of the window
static void SetDialogFont( wxDC& dc, wxWindow* window ) { dc.SetFont( window->GetFont() ); }
static int Line( const wxWindow* window ) { return window->GetCharHeight(); }
static wxSize Extent( wxWindow* window, const wxString& text ) { return window->GetTextExtent( text ); }
static Colours ColoursOf( wxWindow* window )
{
    Colours c;
    c.back = window->GetParent()->GetBackgroundColour();
    c.text = wxSystemSettings::GetColour( wxSYS_COLOUR_WINDOWTEXT );
    c.field = wxSystemSettings::GetColour( wxSYS_COLOUR_WINDOW );
    c.bar = c.tab = c.back;
    return c;
}
#endif

static void Fill( wxDC& dc, wxWindow* window )
{
    dc.SetPen( *wxTRANSPARENT_PEN );
    dc.SetBrush( wxBrush( window->GetParent()->GetBackgroundColour() ) );
    dc.DrawRectangle( wxPoint( 0, 0 ), window->GetClientSize() );
}

// ---------------------------------------------------------------- TouchButton

TouchButton::TouchButton( wxWindow* parent, Arrow arrow, std::function<void()> tapped )
    : TouchControl( parent, wxID_ANY ), m_arrow( arrow ), m_usable( true )
{
    const int h = Line( this );
    SetMinSize( wxSize( 5 * h / 2, 2 * h ) );
    Bind( wxEVT_PAINT, &TouchButton::OnPaint, this );
    OnTap( this, [this, tapped]() {
        // Later, not inside the event of the touch: a window has its own events
        if ( m_usable ) CallAfter( [tapped]() { tapped(); } );
    } );
#ifndef OWN_TITLE_ROW
    Bind( wxEVT_CHAR_HOOK, [this, tapped]( wxKeyEvent& event ) {
        const int key = event.GetKeyCode();
        if ( m_usable && ( key == WXK_SPACE || key == WXK_RETURN || key == WXK_NUMPAD_ENTER ) )
            CallAfter( [tapped]() { tapped(); } );
        else
            event.Skip();
    } );
    Bind( wxEVT_SET_FOCUS, [this]( wxFocusEvent& event ) { Refresh(); event.Skip(); } );
    Bind( wxEVT_KILL_FOCUS, [this]( wxFocusEvent& event ) { Refresh(); event.Skip(); } );
#endif
}

bool TouchButton::AcceptsFocus() const
{
#ifdef OWN_TITLE_ROW
    return false;
#else
    return IsShown() && IsEnabled();    // with the Tab key
#endif
}

void TouchButton::SetText( const wxString& text )
{
    m_text = text;
    RepaintNow( this );
}

void TouchButton::SetUsable( bool usable )
{
    m_usable = usable;
    Refresh();
}

void TouchButton::OnPaint( wxPaintEvent& )
{
    wxPaintDC dc( this );
    Fill( dc, this );
    const Colours c = ColoursOf( this );
    const wxSize size = GetClientSize();
    const int h = Line( this ), line = wxMax( 1, h / 12 );
    dc.SetPen( HasFocus() ? wxPen( wxColour( 0, 0x78, 0xd7 ), 2 * line ) : wxPen( Mix( c.back, c.text, 0.5 ), line ) );
    dc.SetBrush( wxBrush( Mix( c.field, c.text, 0.1 ) ) );
    dc.DrawRoundedRectangle( line / 2, line / 2, size.x - line, size.y - line, h / 4 );

    const wxColour ink = m_usable ? c.text : Mix( c.field, c.text, 0.35 );
    wxPoint middle( size.x / 2, size.y / 2 );
    if ( !m_text.empty() )
    {
        SetDialogFont( dc, this );
        dc.SetTextForeground( ink );
        dc.SetBackgroundMode( wxTRANSPARENT );
        const wxSize text = dc.GetTextExtent( m_text );
        const int room = m_arrow == NO_ARROW ? size.x : size.x - 3 * h / 2;
        dc.DrawText( m_text, wxMax( h / 4, ( room - text.x ) / 2 ), ( size.y - text.y ) / 2 );
        middle.x = size.x - h;
    }
    if ( m_arrow == NO_ARROW ) return;
    // An arrow drawn, as the characters for it are not in every font
    const int a = h / 2, b = 2 * h / 5;
    wxPoint tip[3];
    if ( m_arrow == DOWN )
    {
        tip[0] = middle + wxPoint( -a, -b / 2 - 1 );
        tip[1] = middle + wxPoint( a, -b / 2 - 1 );
        tip[2] = middle + wxPoint( 0, b );
    }
    else
    {
        const int d = m_arrow == LEFT ? 1 : -1;
        tip[0] = middle + wxPoint( d * b, -a );
        tip[1] = middle + wxPoint( d * b, a );
        tip[2] = middle + wxPoint( -d * b, 0 );
    }
    dc.SetPen( *wxTRANSPARENT_PEN );
    dc.SetBrush( wxBrush( ink ) );
    dc.DrawPolygon( 3, tip );
}

// ------------------------------------------------------------------ TouchDate

static wxString DateText( const wxDateTime& date )
{
    return date.Format( "%d %b %Y" );
}

TouchDate::TouchDate( wxWindow* parent )
    : TouchControl( parent, wxID_ANY ), m_date( wxDateTime::Today() )
{
    const int h = Line( this );
    TouchButton* before = new TouchButton( this, TouchButton::LEFT, [this]() { Change( m_date - wxDateSpan::Day() ); } );
    m_button = new TouchButton( this, TouchButton::DOWN, [this]() { Choose(); } );
    m_button->SetMinSize( wxSize( Extent( this, "00 MMMM 0000" ).x + 2 * h, 2 * h ) );
    m_button->SetText( DateText( m_date ) );
    TouchButton* after = new TouchButton( this, TouchButton::RIGHT, [this]() { Change( m_date + wxDateSpan::Day() ); } );

    wxBoxSizer* sizer = new wxBoxSizer( wxHORIZONTAL );
    sizer->Add( before, 0, wxEXPAND );
    sizer->Add( m_button, 1, wxEXPAND | wxLEFT | wxRIGHT, h / 3 );
    sizer->Add( after, 0, wxEXPAND );
    SetSizer( sizer );
    SetMinSize( sizer->CalcMin() );
    Bind( wxEVT_PAINT, [this]( wxPaintEvent& ) { wxPaintDC dc( this ); Fill( dc, this ); } );
}

void TouchDate::SetValue( const wxDateTime& date )
{
    m_date = date;
    m_button->SetText( DateText( date ) );
}

void TouchDate::Change( const wxDateTime& date )
{
    if ( !date.IsValid() || date.IsSameDate( m_date ) ) return;
    SetValue( date );
    wxDateEvent event( this, date, wxEVT_DATE_CHANGED );
    ProcessWindowEvent( event );
}

void TouchDate::Choose()
{
    CalendarDialog dialog( wxGetTopLevelParent( this ), m_date );
    if ( dialog.ShowModal() == wxID_OK ) Change( dialog.GetDate() );
}

// -------------------------------------------------------------------- PortBox

#ifdef OWN_TITLE_ROW

PortBox::PortBox( wxWindow* parent ) : TouchControl( parent, wxID_ANY )
{
    const int h = Line( this );
    m_text = new wxTextCtrl( this, wxID_ANY );
    m_text->SetMinSize( wxSize( Extent( this, "0000000000000000" ).x, 2 * h ) );
    m_button = new TouchButton( this, TouchButton::DOWN, [this]() { Choose(); } );
    m_button->SetUsable( false );

    wxBoxSizer* sizer = new wxBoxSizer( wxHORIZONTAL );
    sizer->Add( m_text, 1, wxEXPAND | wxRIGHT, h / 4 );
    sizer->Add( m_button, 0, wxEXPAND );
    SetSizer( sizer );
    SetMinSize( sizer->CalcMin() );
    Bind( wxEVT_PAINT, [this]( wxPaintEvent& ) { wxPaintDC dc( this ); Fill( dc, this ); } );
}

void PortBox::Clear()
{
    m_names.Clear();
    m_button->SetUsable( false );
}

void PortBox::Append( const wxArrayString& names )
{
    for ( size_t i = 0; i < names.GetCount(); i++ ) m_names.Add( names[i] );
    m_button->SetUsable( !m_names.IsEmpty() );
}

void PortBox::Choose()
{
    const int h = Line( this );
    // A copy: SetValue below sends an event, whose handler may change the list
    const wxArrayString names = m_names;
    wxString chosen;
    {
        wxDialog dialog( wxGetTopLevelParent( this ), wxID_ANY, _("Name") );
        TouchList* list = new TouchList( &dialog, wxID_ANY, wxDefaultPosition,
                                         wxSize( 16 * h, wxMin( 10, wxMax( 4, (int)names.GetCount() + 1 ) ) * 2 * h ), 0 );
        list->SetNames( names );
        wxBoxSizer* sizer = new wxBoxSizer( wxVERTICAL );
        sizer->Add( list, 1, wxEXPAND );
        dialog.SetSizer( sizer );
        std::vector<ScrolledPage*> pages;
        pages.push_back( list );
        SetUpDialog( &dialog, pages );
        list->Bind( wxEVT_LIST_ITEM_SELECTED, [&]( wxListEvent& event ) {
            const long index = event.GetIndex();
            if ( index < 0 || index >= (long)names.GetCount() || !chosen.empty() ) return;
            chosen = names[index];
            dialog.EndModal( wxID_OK );
        } );
        dialog.ShowModal();
    }
    if ( !chosen.empty() ) SetValue( chosen );
}

#endif  // OWN_TITLE_ROW

// ------------------------------------------------------------- CalendarDialog

// Six weeks, from Monday to Sunday
class CalendarDialog::Days : public TouchControl
{
public:
    Days( CalendarDialog* dialog, wxWindow* parent ) : TouchControl( parent, wxID_ANY ), m_dialog( dialog ), m_moved( false )
    {
        const int h = Line( this );
        SetMinSize( wxSize( 7 * wxMax( 2 * h, Extent( this, "MMM" ).x + h / 2 ), h * 3 / 2 + 6 * ( 2 * h ) ) );
        Bind( wxEVT_PAINT, &Days::OnPaint, this );
        Bind( wxEVT_SIZE, [this]( wxSizeEvent& event ) { event.Skip(); Refresh(); } );
        OnDrag( this,
            [this]( const wxPoint& at ) { m_at = ScreenToClient( at ); m_moved = false; },
            [this, h]( const wxPoint& by ) { if ( abs( by.x ) > h || abs( by.y ) > h ) m_moved = true; },
            [this]() {
                const int head = Head();
                if ( m_moved || m_at.y < head || !wxRect( GetClientSize() ).Contains( m_at ) ) return;
                const int row = wxMin( 5, ( m_at.y - head ) * 6 / wxMax( 1, GetClientSize().y - head ) );
                const wxDateTime day = Day( row * 7 + wxMin( 6, m_at.x * 7 / GetClientSize().x ) );
                m_moved = true;     // one touch can arrive twice
                CalendarDialog* dialog = m_dialog;
                dialog->CallAfter( [dialog, day]() { dialog->Chosen( day ); } );
            } );
    }

private:
    int Head() const { return Line( this ) * 3 / 2; }

    wxDateTime Day( int index ) const
    {
        wxDateTime first = m_dialog->m_month;
        return first + wxDateSpan::Days( index - ( first.GetWeekDay() + 6 ) % 7 );
    }

    void OnPaint( wxPaintEvent& )
    {
        wxPaintDC dc( this );
        const Colours c = ColoursOf( this );
        const wxSize size = GetClientSize();
        const int h = Line( this ), head = Head();
        dc.SetPen( *wxTRANSPARENT_PEN );
        dc.SetBrush( wxBrush( c.back ) );
        dc.DrawRectangle( wxPoint( 0, 0 ), size );
        SetDialogFont( dc, this );
        dc.SetBackgroundMode( wxTRANSPARENT );
        for ( int i = -7; i < 42; i++ )
        {
            const int column = ( i + 7 ) % 7, row = i < 0 ? 0 : i / 7;
            wxRect cell( column * size.x / 7, i < 0 ? 0 : head + row * ( size.y - head ) / 6, size.x / 7,
                         i < 0 ? head : ( size.y - head ) / 6 );
            const wxDateTime day = Day( i < 0 ? column : i );
            wxColour ink = c.text;
            wxString text;
            if ( i < 0 )
            {
                text = wxDateTime::GetWeekDayName( day.GetWeekDay(), wxDateTime::Name_Abbr );
                ink = Mix( c.back, c.text, 0.7 );
            }
            else
            {
                text << (int)day.GetDay();
                if ( day.GetMonth() != m_dialog->m_month.GetMonth() ) ink = Mix( c.back, c.text, 0.45 );
                cell.Deflate( wxMax( 1, h / 10 ) );
                const bool chosen = day.IsSameDate( m_dialog->m_date );
                if ( chosen ) ink = *wxWHITE;
                dc.SetPen( day.IsSameDate( wxDateTime::Today() ) ? wxPen( c.text, wxMax( 1, h / 12 ) ) : *wxTRANSPARENT_PEN );
                dc.SetBrush( wxBrush( chosen ? wxColour( 0, 0x78, 0xd7 ) : Mix( c.back, c.text, 0.08 ) ) );
                dc.DrawRoundedRectangle( cell, h / 4 );
            }
            dc.SetTextForeground( ink );
            dc.DrawLabel( text, cell, wxALIGN_CENTER );
        }
    }

    CalendarDialog* m_dialog;
    wxPoint m_at;
    bool m_moved;
};

CalendarDialog::CalendarDialog( wxWindow* parent, const wxDateTime& date )
    : wxDialog( parent, wxID_ANY, _("Date") ), m_date( date ),
      m_month( 1, date.GetMonth(), date.GetYear() ), m_chosen( wxInvalidDateTime )
{
    const int h = Line( this );
#ifdef OWN_TITLE_ROW
    ScrolledPage* scrolled = new ScrolledPage( this );
    wxWindow* page = scrolled->Contents();
#else
    wxPanel* page = new wxPanel( this );
#endif

    wxBoxSizer* top = new wxBoxSizer( wxHORIZONTAL );
    m_title = new wxStaticText( page, wxID_ANY, "MMMMMMMMMM 0000", wxDefaultPosition, wxDefaultSize,
                                wxALIGN_CENTRE_HORIZONTAL | wxST_NO_AUTORESIZE );
    top->Add( new TouchButton( page, TouchButton::LEFT, [this]() { ShowMonth( -1 ); } ), 0, wxEXPAND );
    top->Add( m_title, 1, wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT, h / 4 );
    top->Add( new TouchButton( page, TouchButton::RIGHT, [this]() { ShowMonth( 1 ); } ), 0, wxEXPAND );
    m_days = new Days( this, page );

    wxBoxSizer* contents = new wxBoxSizer( wxVERTICAL );
    contents->Add( top, 0, wxEXPAND | wxALL, h / 4 );
    contents->Add( m_days, 1, wxEXPAND | wxLEFT | wxRIGHT, h / 4 );
    page->SetSizer( contents );

    wxBoxSizer* all = new wxBoxSizer( wxVERTICAL );
#ifdef OWN_TITLE_ROW
    all->Add( scrolled, 1, wxEXPAND );
#else
    all->Add( page, 1, wxEXPAND );
#endif
    wxStdDialogButtonSizer* buttons = new wxStdDialogButtonSizer();
    buttons->AddButton( new wxButton( this, wxID_CANCEL ) );
    buttons->Realize();
    all->Add( buttons, 0, wxEXPAND | wxBOTTOM, h / 4 );
#ifdef OWN_TITLE_ROW
    SetSizer( all );
    std::vector<ScrolledPage*> pages;
    pages.push_back( scrolled );
    SetUpDialog( this, pages );
#else
    SetSizerAndFit( all );
    CentreOnParent();
#endif
    ShowMonth( 0 );
}

void CalendarDialog::ShowMonth( int months )
{
    m_month += wxDateSpan::Months( months );
    m_title->SetLabel( wxDateTime::GetMonthName( m_month.GetMonth() ) + wxString::Format( " %d", m_month.GetYear() ) );
    m_title->GetParent()->Layout();
    RepaintNow( m_days );
}

void CalendarDialog::Chosen( const wxDateTime& date )
{
    if ( m_chosen.IsValid() ) return;
    m_chosen = date;
    EndModal( wxID_OK );
}
