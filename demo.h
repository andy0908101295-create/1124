#pragma once
#include <wx/string.h>
#include <wx/stattext.h>
#include <wx/listbox.h>
#include <wx/button.h>
#include <wx/sizer.h>
#include <wx/panel.h>
#include <wx/scrolwin.h>
#include <wx/listctrl.h>
#include <wx/frame.h>

class MyFrame1 : public wxFrame {
protected:
    wxPanel* pnl_MainContent;
    wxPanel* pnl_Left_Func;
    wxStaticText* m_staticText8;
    wxListBox* m_listBox8;
    wxButton* m_button1;
    wxPanel* pnl_Center_Menu;
    wxButton* m_button3;
    wxButton* m_button4;
    wxButton* m_button5;
    wxScrolledWindow* m_scrolledWindow1;
    wxPanel* m_panel11;
    wxPanel* pnl_Right_Cart;
    wxListCtrl* m_listCtrl1;
    wxStaticText* m_staticText9;
    wxButton* m_button2;

public:
    MyFrame1(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("ÂIÀ\¨t²Î POS"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(800, 600), long style = wxDEFAULT_FRAME_STYLE | wxTAB_TRAVERSAL);
    ~MyFrame1();
};