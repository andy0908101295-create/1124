///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "MyProjectBase.h"

///////////////////////////////////////////////////////////////////////////

EntryFrameBase::EntryFrameBase(wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style) : wxFrame(parent, id, title, pos, size, style)
{
	this->SetSizeHints(wxDefaultSize, wxDefaultSize);
	this->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));

	wxBoxSizer* bSizer1;
	bSizer1 = new wxBoxSizer(wxVERTICAL);

	m_staticText1 = new wxStaticText(this, wxID_ANY, _("請選擇點餐模式"), wxDefaultPosition, wxDefaultSize, 0);
	m_staticText1->Wrap(-1);
	bSizer1->Add(m_staticText1, 1, wxALIGN_CENTER | wxALL, 40);

	m_panelTableNo = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL);
	m_panelTableNo->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_INFOBK));
	m_panelTableNo->Hide();

	wxBoxSizer* bSizer2;
	bSizer2 = new wxBoxSizer(wxHORIZONTAL);

	m_staticText2 = new wxStaticText(m_panelTableNo, wxID_ANY, _("桌號:"), wxDefaultPosition, wxDefaultSize, 0);
	m_staticText2->Wrap(-1);
	bSizer2->Add(m_staticText2, 0, wxALL, 5);

	m_textCtrlTableNo = new wxTextCtrl(m_panelTableNo, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0);
	bSizer2->Add(m_textCtrlTableNo, 0, wxALL, 5);


	m_panelTableNo->SetSizer(bSizer2);
	m_panelTableNo->Layout();
	bSizer2->Fit(m_panelTableNo);
	bSizer1->Add(m_panelTableNo, 1, wxEXPAND | wxALL, 5);

	wxBoxSizer* bSizer8;
	bSizer8 = new wxBoxSizer(wxHORIZONTAL);

	m_button8 = new wxButton(this, wxID_ANY, _("下一步"), wxDefaultPosition, wxDefaultSize, 0);
	m_button8->Hide();

	bSizer8->Add(m_button8, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

	m_buttonBack = new wxButton(this, wxID_ANY, _("返回"), wxDefaultPosition, wxDefaultSize, 0);
	m_buttonBack->Hide();

	bSizer8->Add(m_buttonBack, 0, wxTOP | wxBOTTOM | wxALIGN_CENTER_VERTICAL, 5);

	m_buttonDineIn = new wxButton(this, wxID_ANY, _("內用"), wxDefaultPosition, wxDefaultSize, 0);
	m_buttonDineIn->SetBackgroundColour(wxColour(255, 128, 192));

	bSizer8->Add(m_buttonDineIn, 1, wxEXPAND, 5);

	m_buttonTakeOut = new wxButton(this, wxID_ANY, _("外帶"), wxDefaultPosition, wxDefaultSize, 0);
	m_buttonTakeOut->SetBackgroundColour(wxColour(255, 128, 0));

	bSizer8->Add(m_buttonTakeOut, 1, wxEXPAND, 5);


	bSizer1->Add(bSizer8, 1, wxEXPAND, 5);


	this->SetSizer(bSizer1);
	this->Layout();

	this->Centre(wxBOTH);

	// Connect Events
	m_buttonDineIn->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(EntryFrameBase::OnDineInClicked), NULL, this);
	m_buttonTakeOut->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(EntryFrameBase::OnTakeOutClicked), NULL, this);
}

EntryFrameBase::~EntryFrameBase()
{
}
