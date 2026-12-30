// Header bar and resize corner on Android: see window_header.h

#include "window_header.h"

#ifdef OWN_TITLE_ROW

#include <wx/dialog.h>
#include <wx/statbox.h>
#ifdef __OCPN__ANDROID__
#include <QtWidgets/QWidget>
#endif

using namespace android_dialog;

// Smaller than this something would be cut off
static wxSize LeastSize(wxTopLevelWindow* window)
{
    wxSize least = window->GetSizer()->CalcMin();
    least.y = wxMax(least.y, 6 * LineHeight());
    least = window->ClientToWindowSize(least);
    least.DecTo(UsableScreen().GetSize());
    return least;
}

static Frame FrameOf(wxTopLevelWindow* window)
{
    Frame frame;
    frame.rect = [window]() { return window->GetRect(); };
    frame.move = [window](const wxPoint& pos) { window->Move(pos); };
    frame.resize = [window](const wxSize& wanted) {
        wxSize size = wanted;
        size.IncTo(LeastSize(window));
        if ( size == window->GetSize() ) return;
        window->SetSize(size);
        window->Layout();
    };
    frame.close = [window]() {
        wxDialog* dialog = wxDynamicCast(window, wxDialog);
        if ( dialog && dialog->IsModal() )
            dialog->EndModal(wxID_CANCEL);
        else
            window->Close();
    };
    return frame;
}

static TitleRow* HeaderOf(wxTopLevelWindow* window)
{
    for ( wxWindow* child : window->GetChildren() )
        if ( TitleRow* row = dynamic_cast<TitleRow*>(child) ) return row;
    return NULL;
}

// The scroll bars of drop-down lists: as wide as those of ScrolledPage
static void StyleListBars(wxWindow* window)
{
#ifdef __OCPN__ANDROID__
    const int line = LineHeight(), width = ScrollBarWidth(), low = ScrollBarHeight();
    const Colours c = OpenCPNColours();
    const wxString back = Mix(c.back, c.text, 0.1).GetAsString(wxC2S_HTML_SYNTAX);
    const wxString handle = Mix(c.back, c.text, 0.5).GetAsString(wxC2S_HTML_SYNTAX);
    wxString css;
    css << "QScrollBar:vertical { border: 0px; margin: 0px; background: " << back << "; width: " << width << "px; }"
        << "QScrollBar:horizontal { border: 0px; margin: 0px; background: " << back << "; height: " << low << "px; }"
        << "QScrollBar::handle { background: " << handle << "; border-radius: " << low / 4 << "px; }"
        << "QScrollBar::handle:vertical { min-height: " << 2 * line << "px; }"
        << "QScrollBar::handle:horizontal { min-width: " << 2 * line << "px; }"
        << "QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; border: 0px; }";
    if ( window->GetHandle() ) window->GetHandle()->setStyleSheet(QString::fromUtf8(css.utf8_str().data()));
#else
    wxUnusedVar(window);
#endif
}

void SetSizerWithHeader(wxTopLevelWindow* window, wxSizer* contents, int height)
{
    // The window's own pan gesture would take the drags on the header bar
    IgnorePan(window);
    wxBoxSizer* outer = new wxBoxSizer(wxVERTICAL);
    TitleRow* header = new TitleRow(window, window->GetTitle(), FrameOf(window));
    if ( height > 0 )
    {
        for ( wxWindow* child : header->GetChildren() )
        {
            if ( wxDynamicCast(child, wxButton) )
                child->SetMinSize(wxSize(height, height));
            else
                child->SetMinSize(wxSize(child->GetMinSize().x, wxMin(height, child->GetMinSize().y)));
        }
        header->SetMinSize(wxSize(-1, height));
    }
    outer->Add(header, 0, wxEXPAND);
    outer->Add(contents, 1, wxEXPAND);
    window->SetSizer(outer);
    StyleListBars(window);
}

wxSizer* RowWithCorner(wxTopLevelWindow* window, wxSizer* buttons, int border, bool centre)
{
    wxBoxSizer* row = new wxBoxSizer(wxHORIZONTAL);
    if ( centre ) row->AddStretchSpacer(1);
    row->Add(buttons, centre ? 0 : 1, wxALL, border);
    if ( centre ) row->AddStretchSpacer(1);
    row->Add(NewResizeGrip(window, FrameOf(window)), 0, wxALIGN_BOTTOM);
    return row;
}

// Labels and the boxes around groups take the finger: let them scroll the page
static void DragLabels(ScrolledPage* page, wxWindow* window)
{
    for ( wxWindow* child : window->GetChildren() )
        if ( wxDynamicCast(child, wxStaticText) || wxDynamicCast(child, wxStaticBox) ) page->DragToScroll(child);
}

void FitWithHeader(wxTopLevelWindow* window, ScrolledPage* page, int highest)
{
    const wxRect screen = UsableScreen();
    if ( page )
    {
        DragLabels(page, page->Contents());
        wxSize all = page->Contents()->GetSizer()->CalcMin();
        if ( highest > 0 && all.y > highest )
            all = wxSize(all.x + ScrollBarWidth(), highest);
        page->SetMinSize(all);
    }
    wxSize size = window->ClientToWindowSize(window->GetSizer()->CalcMin());
    if ( page )
    {
        page->SetMinSize(wxSize(1, 1));
        if ( size.y > screen.height ) size.x += ScrollBarWidth();
    }
    size.DecTo(screen.GetSize());
    window->SetMinSize(wxDefaultSize);
    PlaceOnScreen(window, wxRect(screen.x + (screen.width - size.x) / 2,
                                 screen.y + (screen.height - size.y) / 2, size.x, size.y));
    window->Layout();
    if ( page ) page->FitContents();
}

void UpdateHeader(wxTopLevelWindow* window)
{
    if ( TitleRow* row = HeaderOf(window) )
    {
        row->SetCaption(window->GetTitle());
        row->SetColours();
        StyleListBars(window);
    }
}

#endif
