///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "demo.h"

///////////////////////////////////////////////////////////////////////////

MyFrame1::MyFrame1(wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style) : wxFrame(parent, id, title, pos, size, style)
{
	this->SetSizeHints(wxDefaultSize, wxDefaultSize);

	wxBoxSizer* bSizer25;
	bSizer25 = new wxBoxSizer(wxVERTICAL);

	pnl_MainContent = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL);
	wxBoxSizer* bSizer26;
	bSizer26 = new wxBoxSizer(wxHORIZONTAL);

	pnl_Left_Func = new wxPanel(pnl_MainContent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL);
	wxBoxSizer* bSizer27;
	bSizer27 = new wxBoxSizer(wxVERTICAL);

	m_staticText8 = new wxStaticText(pnl_Left_Func, wxID_ANY, _("桌號清單"), wxDefaultPosition, wxDefaultSize, 0);
	m_staticText8->Wrap(-1);
	bSizer27->Add(m_staticText8, 0, wxALL, 5);

	m_listBox8 = new wxListBox(pnl_Left_Func, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0, NULL, 0);
	bSizer27->Add(m_listBox8, 1, wxEXPAND, 5);

	m_button1 = new wxButton(pnl_Left_Func, wxID_ANY, _("設置/登出"), wxDefaultPosition, wxDefaultSize, 0);
	bSizer27->Add(m_button1, 0, wxALL, 5);


	pnl_Left_Func->SetSizer(bSizer27);
	pnl_Left_Func->Layout();
	bSizer27->Fit(pnl_Left_Func);
	bSizer26->Add(pnl_Left_Func, 0, wxEXPAND, 5);

	pnl_Center_Menu = new wxPanel(pnl_MainContent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL);
	wxBoxSizer* bSizer28;
	bSizer28 = new wxBoxSizer(wxVERTICAL);

	wxBoxSizer* bSizer30;
	bSizer30 = new wxBoxSizer(wxHORIZONTAL);

	m_button3 = new wxButton(pnl_Center_Menu, wxID_ANY, _("主食"), wxDefaultPosition, wxDefaultSize, 0);
	bSizer30->Add(m_button3, 0, wxALL, 5);

	m_button4 = new wxButton(pnl_Center_Menu, wxID_ANY, _("飲料"), wxDefaultPosition, wxDefaultSize, 0);
	bSizer30->Add(m_button4, 0, wxALL, 5);

	m_button5 = new wxButton(pnl_Center_Menu, wxID_ANY, _("甜點"), wxDefaultPosition, wxDefaultSize, 0);
	bSizer30->Add(m_button5, 0, wxALL, 5);

	m_scrolledWindow1 = new wxScrolledWindow(pnl_Center_Menu, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL | wxVSCROLL);
	m_scrolledWindow1->SetScrollRate(0, 20);
	wxGridSizer* gSizer1;
	gSizer1 = new wxGridSizer(0, 4, 5, 5);

	m_panel11 = new wxPanel(m_scrolledWindow1, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL);
	gSizer1->Add(m_panel11, 1, wxEXPAND | wxALL, 5);


	m_scrolledWindow1->SetSizer(gSizer1);
	m_scrolledWindow1->Layout();
	gSizer1->Fit(m_scrolledWindow1);
	bSizer30->Add(m_scrolledWindow1, 1, wxEXPAND, 5);


	bSizer28->Add(bSizer30, 1, wxEXPAND, 5);


	pnl_Center_Menu->SetSizer(bSizer28);
	pnl_Center_Menu->Layout();
	bSizer28->Fit(pnl_Center_Menu);
	bSizer26->Add(pnl_Center_Menu, 1, wxEXPAND, 5);

	pnl_Right_Cart = new wxPanel(pnl_MainContent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL);
	wxBoxSizer* bSizer29;
	bSizer29 = new wxBoxSizer(wxVERTICAL);

	m_listCtrl1 = new wxListCtrl(pnl_Right_Cart, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_ICON);
	bSizer29->Add(m_listCtrl1, 1, wxEXPAND, 5);

	m_staticText9 = new wxStaticText(pnl_Right_Cart, wxID_ANY, _("總計金額: $0.00"), wxDefaultPosition, wxDefaultSize, 0);
	m_staticText9->Wrap(-1);
	bSizer29->Add(m_staticText9, 0, wxALIGN_RIGHT, 5);

	m_button2 = new wxButton(pnl_Right_Cart, wxID_ANY, _("結帳 (F1)\n"), wxDefaultPosition, wxDefaultSize, 0);
	bSizer29->Add(m_button2, 0, wxEXPAND, 5);


	pnl_Right_Cart->SetSizer(bSizer29);
	pnl_Right_Cart->Layout();
	bSizer29->Fit(pnl_Right_Cart);
	bSizer26->Add(pnl_Right_Cart, 0, wxEXPAND, 5);


	pnl_MainContent->SetSizer(bSizer26);
	pnl_MainContent->Layout();
	bSizer26->Fit(pnl_MainContent);
	bSizer25->Add(pnl_MainContent, 1, wxEXPAND, 5);


	this->SetSizer(bSizer25);
	this->Layout();

	this->Centre(wxBOTH);
}

MyFrame1::~MyFrame1()
{
}
