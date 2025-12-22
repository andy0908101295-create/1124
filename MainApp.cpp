#include "MainApp.h"
#include <wx/menu.h>     // 解決截圖 1 的 wxMenu 錯誤
#include <wx/msgdlg.h>
#include <wx/accel.h>
#include <wx/image.h>
#include <wx/statbmp.h>
#include <wx/wfstream.h>

wxIMPLEMENT_APP(MyApp);

// ===================== ScanCardDialog 實作 =====================
ScanCardDialog::ScanCardDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, wxT("支付確認"), wxDefaultPosition, wxSize(300, 200)) {
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText* text = new wxStaticText(this, wxID_ANY, wxT("請出示條碼或感應卡片"), wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
    text->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    wxButton* btnNext = new wxButton(this, wxID_OK, wxT("下一步"));
    sizer->AddStretchSpacer();
    sizer->Add(text, 0, wxALIGN_CENTER | wxALL, 20);
    sizer->Add(btnNext, 0, wxALIGN_CENTER | wxBOTTOM, 20);
    sizer->AddStretchSpacer();
    SetSizer(sizer);
}

// ===================== PaymentDialog 實作 =====================
PaymentDialog::PaymentDialog(wxWindow* parent, double originalTotal, const std::vector<CartItem>& items)
    : wxDialog(parent, wxID_ANY, wxT("結帳付款"), wxDefaultPosition, wxSize(400, 500)),
    m_originalTotal(originalTotal), m_finalTotal(originalTotal), m_items(items), m_itemPointers(*(new std::vector<CartItem*>())) {

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxStaticBoxSizer* topSizer = new wxStaticBoxSizer(wxVERTICAL, this, wxT("優惠券折扣"));
    wxBoxSizer* couponRow = new wxBoxSizer(wxHORIZONTAL);
    m_couponInput = new wxTextCtrl(this, wxID_ANY, wxEmptyString);
    wxButton* btnApply = new wxButton(this, wxID_ANY, wxT("套用"));
    couponRow->Add(m_couponInput, 1, wxALL, 5);
    couponRow->Add(btnApply, 0, wxALL, 5);
    topSizer->Add(couponRow, 0, wxEXPAND);
    btnApply->Bind(wxEVT_BUTTON, &PaymentDialog::OnApplyCoupon, this);

    wxStaticBoxSizer* midSizer = new wxStaticBoxSizer(wxVERTICAL, this, wxT("付款方式"));
    wxArrayString choices;
    choices.Add(wxT("現金付款")); choices.Add(wxT("LINE Pay")); choices.Add(wxT("Apple Pay")); choices.Add(wxT("信用卡"));
    m_payMethod = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices);
    m_payMethod->SetSelection(0);
    midSizer->Add(m_payMethod, 0, wxEXPAND | wxALL, 10);

    wxStaticBoxSizer* botSizer = new wxStaticBoxSizer(wxVERTICAL, this, wxT("訂單摘要"));
    wxTextCtrl* summary = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(-1, 100), wxTE_MULTILINE | wxTE_READONLY);
    wxString content;
    for (const auto& i : m_items) content += wxString::Format(wxT("%s x%d - $%.0f\n"), i.name, i.quantity, i.price * i.quantity);
    summary->SetValue(content);
    m_priceLabel = new wxStaticText(this, wxID_ANY, wxString::Format(wxT("應付總額：$%.2f"), m_finalTotal));
    m_priceLabel->SetFont(wxFont(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    m_priceLabel->SetForegroundColour(*wxRED);
    botSizer->Add(summary, 1, wxEXPAND | wxALL, 5);
    botSizer->Add(m_priceLabel, 0, wxALIGN_RIGHT | wxALL, 5);

    wxButton* btnConfirm = new wxButton(this, wxID_ANY, wxT("確認支付"));
    btnConfirm->Bind(wxEVT_BUTTON, &PaymentDialog::OnConfirm, this);

    mainSizer->Add(topSizer, 1, wxEXPAND | wxALL, 10);
    mainSizer->Add(midSizer, 1, wxEXPAND | wxALL, 10);
    mainSizer->Add(botSizer, 1, wxEXPAND | wxALL, 10);
    mainSizer->Add(btnConfirm, 0, wxALIGN_CENTER | wxBOTTOM, 10);
    SetSizer(mainSizer);
}

void PaymentDialog::OnApplyCoupon(wxCommandEvent& event) {
    if (m_couponInput->GetValue().Upper() == wxT("DISCOUNT")) {
        m_finalTotal = m_originalTotal * 0.9;
        wxMessageBox(wxT("已套用 9 折優惠！"));
    }
    else { m_finalTotal = m_originalTotal; }
    m_priceLabel->SetLabel(wxString::Format(wxT("應付總額：$%.2f"), m_finalTotal));
}

void PaymentDialog::OnConfirm(wxCommandEvent& event) {
    wxString method = m_payMethod->GetString(m_payMethod->GetSelection());
    if (method == wxT("現金付款")) {
        wxMessageBox(wxT("請到櫃台進行現金結帳。"), wxT("前往櫃台"));
        EndModal(wxID_OK);
    }
    else {
        this->Hide();
        ScanCardDialog scanDial(this);
        if (scanDial.ShowModal() == wxID_OK) {
            wxMessageBox(wxT("支付成功！感謝您的訂購。"), wxT("系統訊息"));
            EndModal(wxID_OK);
        }
        else { this->Show(); }
    }
}

// ===================== EntryFrame 實作 (解決截圖 2 問題) =====================
EntryFrame::EntryFrame(wxWindow* parent) : EntryFrameBase(parent) {
    m_buttonDineIn->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &EntryFrame::OnDineInClicked, this);
    m_buttonTakeOut->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &EntryFrame::OnTakeOutClicked, this);
    m_button8->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &EntryFrame::OnNextStep, this);
    m_buttonBack->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &EntryFrame::OnBackClicked, this);
    HideTablePanelAndControls();
}

void EntryFrame::HideTablePanelAndControls() { m_panelTableNo->Hide(); m_button8->Hide(); m_buttonBack->Hide(); this->Layout(); }

void EntryFrame::OnDineInClicked(wxCommandEvent& event) {
    m_panelTableNo->Show(); m_button8->Show(); m_buttonBack->Show();
    m_buttonDineIn->Hide(); m_buttonTakeOut->Hide();
    this->Layout(); m_textCtrlTableNo->SetFocus();
}

void EntryFrame::OnTakeOutClicked(wxCommandEvent& event) {
    m_panelTableNo->Hide(); m_button8->Show(); m_buttonBack->Show();
    m_buttonDineIn->Hide(); m_buttonTakeOut->Hide(); this->Layout();
}

void EntryFrame::OnBackClicked(wxCommandEvent& event) { HideTablePanelAndControls(); m_buttonDineIn->Show(); m_buttonTakeOut->Show(); this->Layout(); }

void EntryFrame::OnNextStep(wxCommandEvent& event) {
    wxString type = m_panelTableNo->IsShown() ? wxT("內用") : wxT("外帶");
    wxString table = wxT("N/A");
    if (m_panelTableNo->IsShown()) {
        table = m_textCtrlTableNo->GetValue().Trim();
        if (table.IsEmpty() || !table.IsNumber()) { wxMessageBox(wxT("請輸入有效桌號。")); return; }
    }
    StartPOS(type, table);
}

void EntryFrame::StartPOS(const wxString& orderType, const wxString& tableNo) {
    MainFrameLogic* posFrame = new MainFrameLogic(NULL, orderType, tableNo);
    posFrame->Show(true);
    this->Destroy();
}

// ===================== MainFrameLogic 實作 (解決截圖 3 問題) =====================
MainFrameLogic::MainFrameLogic(wxWindow* parent, const wxString& orderType, const wxString& tableNo)
    : MyFrame1(parent), m_orderType(orderType), m_tableNo(tableNo) {
    this->SetTitle(wxString::Format(wxT("POS點餐系統 - %s (桌號: %s)"), m_orderType, m_tableNo));
    m_listCtrl1->SetWindowStyle(wxLC_REPORT | wxLC_HRULES | wxLC_VRULES);
    m_listCtrl1->ClearAll();
    m_listCtrl1->InsertColumn(0, wxT("名稱"), wxLIST_FORMAT_LEFT, 150);
    m_listCtrl1->InsertColumn(1, wxT("數量"), wxLIST_FORMAT_CENTER, 60);
    m_listCtrl1->InsertColumn(2, wxT("單價"), wxLIST_FORMAT_RIGHT, 80);
    m_listCtrl1->InsertColumn(3, wxT("小計"), wxLIST_FORMAT_RIGHT, 90);
    InitImageCache();
    m_button2->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCheckout, this);
    m_button3->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCategoryClick, this);
    m_button4->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCategoryClick, this);
    m_button5->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCategoryClick, this);
    m_button1->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnLogout, this);
    m_listCtrl1->Bind(wxEVT_LIST_ITEM_RIGHT_CLICK, &MainFrameLogic::OnCartRightClick, this);
    this->Connect(REMOVE_ITEM_BASE_ID, REMOVE_ITEM_BASE_ID + 999, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(MainFrameLogic::OnRemoveItem));
    PopulateMenuPanel(wxT("主食"));
}

void MainFrameLogic::ClearCart() { // 實作 ClearCart，解決 LNK2019
    m_cartItems.clear();
    UpdateCartUI();
    UpdateTotalUI();
}

void MainFrameLogic::OnCheckout(wxCommandEvent& event) {
    if (m_cartItems.empty()) { wxMessageBox(wxT("購物車為空！")); return; }
    double total = 0;
    for (const auto& i : m_cartItems) total += i.price * i.quantity;
    PaymentDialog dial(this, total, m_cartItems);
    if (dial.ShowModal() == wxID_OK) { ClearCart(); }
}

void MainFrameLogic::InitImageCache() {
    wxImage::AddHandler(new wxPNGHandler);
    const wxString imgPath = wxT("images/");
    struct { wxString name; wxString file; } items[] = {
        {wxT("牛肉麵"), wxT("牛肉麵.png")}, {wxT("排骨飯"), wxT("排骨飯.png")}, {wxT("義大利麵"), wxT("義大利麵.png")},
        {wxT("咖哩飯"), wxT("咖哩飯.png")}, {wxT("經典拿鐵"), wxT("經典拿鐵.png")}, {wxT("紅茶"), wxT("紅茶.png")},
        {wxT("柳橙汁"), wxT("柳橙汁.png")}, {wxT("可樂"), wxT("可樂.png")}, {wxT("蘋果派"), wxT("蘋果派.png")},
        {wxT("巧克力蛋糕"), wxT("巧克力蛋糕.png")}, {wxT("提拉米蘇"), wxT("提拉米蘇.png")}, {wxT("布丁"), wxT("布丁.png")}
    };
    for (const auto& it : items) {
        wxString fullPath = imgPath + it.file;
        if (wxFileExists(fullPath)) {
            wxImage img;
            if (img.LoadFile(fullPath, wxBITMAP_TYPE_PNG)) {
                if (img.GetWidth() > 140) img.Rescale(140, 140, wxIMAGE_QUALITY_HIGH);
                m_imageCache[it.name] = wxBitmap(img);
            }
        }
    }
}

void MainFrameLogic::PopulateMenuPanel(const wxString& category) {
    wxGridSizer* gridSizer = dynamic_cast<wxGridSizer*>(m_scrolledWindow1->GetSizer());
    if (!gridSizer) { gridSizer = new wxGridSizer(2, 0, 0); m_scrolledWindow1->SetSizer(gridSizer); }
    gridSizer->Clear(true);
    for (CartItem* ptr : m_itemPointers) delete ptr;
    m_itemPointers.clear();
    std::vector<CartItem> menuItems;
    if (category == wxT("主食")) { menuItems = { {wxT("牛肉麵"), 180.0, 0}, {wxT("排骨飯"), 120.0, 0}, {wxT("義大利麵"), 200.0, 0}, {wxT("咖哩飯"), 160.0, 0} }; }
    else if (category == wxT("飲料")) { menuItems = { {wxT("經典拿鐵"), 75.0, 0}, {wxT("紅茶"), 30.0, 0}, {wxT("柳橙汁"), 65.0, 0}, {wxT("可樂"), 25.0, 0} }; }
    else if (category == wxT("甜點")) { menuItems = { {wxT("蘋果派"), 50.0, 0}, {wxT("巧克力蛋糕"), 90.0, 0}, {wxT("提拉米蘇"), 110.0, 0}, {wxT("布丁"), 60.0, 0} }; }
    for (const auto& item : menuItems) {
        wxPanel* itemPanel = new wxPanel(m_scrolledWindow1, wxID_ANY, wxDefaultPosition, wxSize(160, 200), wxBORDER_SIMPLE);
        itemPanel->SetBackgroundColour(*wxWHITE);
        wxBoxSizer* sz = new wxBoxSizer(wxVERTICAL);
        if (m_imageCache.count(item.name)) { sz->Add(new wxStaticBitmap(itemPanel, wxID_ANY, m_imageCache[item.name]), 0, wxALIGN_CENTER | wxALL, 8); }
        else { wxPanel* ph = new wxPanel(itemPanel, wxID_ANY, wxDefaultPosition, wxSize(140, 100)); ph->SetBackgroundColour(wxColour(240, 240, 240)); sz->Add(ph, 0, wxALIGN_CENTER | wxALL, 8); }
        sz->Add(new wxStaticText(itemPanel, wxID_ANY, item.name), 0, wxALIGN_CENTER);
        sz->Add(new wxStaticText(itemPanel, wxID_ANY, wxString::Format(wxT("$%.0f"), item.price)), 0, wxALIGN_CENTER);
        itemPanel->SetSizerAndFit(sz);
        CartItem* data = new CartItem(item);
        itemPanel->SetClientData(data);
        m_itemPointers.push_back(data);
        itemPanel->Bind(wxEVT_LEFT_DOWN, &MainFrameLogic::OnItemClick, this);
        gridSizer->Add(itemPanel, 0, wxALL, 8);
    }
    m_scrolledWindow1->Layout(); m_scrolledWindow1->FitInside();
}

void MainFrameLogic::OnItemClick(wxMouseEvent& event) {
    wxPanel* p = (wxPanel*)event.GetEventObject();
    CartItem* d = (CartItem*)p->GetClientData();
    bool found = false;
    for (auto& i : m_cartItems) { if (i.name == d->name) { i.quantity++; found = true; break; } }
    if (!found) m_cartItems.push_back({ d->name, d->price, 1 });
    UpdateCartUI(); UpdateTotalUI();
}

void MainFrameLogic::UpdateCartUI() {
    m_listCtrl1->DeleteAllItems();
    for (size_t i = 0; i < m_cartItems.size(); ++i) {
        long idx = m_listCtrl1->InsertItem(i, m_cartItems[i].name);
        m_listCtrl1->SetItem(idx, 1, wxString::Format(wxT("%d"), m_cartItems[i].quantity));
        m_listCtrl1->SetItem(idx, 2, wxString::Format(wxT("%.2f"), m_cartItems[i].price));
        m_listCtrl1->SetItem(idx, 3, wxString::Format(wxT("%.2f"), m_cartItems[i].price * m_cartItems[i].quantity));
    }
}

void MainFrameLogic::UpdateTotalUI() {
    double total = 0;
    for (const auto& i : m_cartItems) total += i.price * i.quantity;
    m_staticText9->SetLabel(wxString::Format(wxT("總計金額: $%.2f"), total));
}

void MainFrameLogic::OnCartRightClick(wxListEvent& event) { wxMenu menu; menu.Append(REMOVE_ITEM_BASE_ID + event.GetIndex(), wxT("移除商品")); PopupMenu(&menu); }

void MainFrameLogic::OnRemoveItem(wxCommandEvent& event) {
    int idx = event.GetId() - REMOVE_ITEM_BASE_ID;
    if (idx >= 0 && idx < (int)m_cartItems.size()) { m_cartItems.erase(m_cartItems.begin() + idx); UpdateCartUI(); UpdateTotalUI(); }
}

void MainFrameLogic::OnCategoryClick(wxCommandEvent& event) { PopulateMenuPanel(((wxButton*)event.GetEventObject())->GetLabel()); }

void MainFrameLogic::OnLogout(wxCommandEvent& event) { EntryFrame* e = new EntryFrame(NULL); e->Show(); this->Destroy(); }

MainFrameLogic::~MainFrameLogic() { for (auto p : m_itemPointers) delete p; }

// ===================== MyApp 實作 (解決截圖 3 的 OnInit 問題) =====================
bool MyApp::OnInit() {
    EntryFrame* e = new EntryFrame(NULL);
    e->Show();
    return true;
}