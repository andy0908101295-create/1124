#include "MainApp.h"
#include <wx/listctrl.h>
#include <wx/stattext.h>
#include <wx/gbsizer.h>
#include <wx/menu.h>
#include <wx/msgdlg.h>
#include <wx/accel.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/event.h>
#include <wx/wfstream.h> // 確保 wxFileExists 可用
#include <wx/image.h>

// ------------------------------------
// (1) 實現 MainFrameLogic 類別 (構造函數)
// ------------------------------------
MainFrameLogic::MainFrameLogic(wxWindow* parent) :
	MyFrame1(parent)
{
	// *** 1.1 ListCtrl 初始化 ***
	// 【強制修正 ListCtrl 樣式】
	m_listCtrl1->SetWindowStyleFlag(wxLC_REPORT | wxLC_HRULES | wxLC_VRULES | wxLC_SINGLE_SEL);
	m_listCtrl1->ClearAll();
	m_listCtrl1->InsertColumn(0, wxT("名稱"), wxLIST_FORMAT_LEFT, 150);
	m_listCtrl1->InsertColumn(1, wxT("數量"), wxLIST_FORMAT_CENTER, 60);
	m_listCtrl1->InsertColumn(2, wxT("單價"), wxLIST_FORMAT_RIGHT, 80);
	m_listCtrl1->InsertColumn(3, wxT("小計"), wxLIST_FORMAT_RIGHT, 90);

	// *** 1.2 圖片預載入邏輯 ***
	// 【新增】預載所有圖片到快取（一次載入，永遠不重複）
	const wxString imgPath = wxT("images/");
	// 確保 wxWidgets 圖片處理器已被初始化
	wxImage::AddHandler(new wxPNGHandler);

	struct { wxString name; wxString file; } items[] = {
		{wxT("牛肉麵"), wxT("牛肉麵.png")}, {wxT("排骨飯"), wxT("排骨飯.png")}, {wxT("義大利麵"), wxT("義大利麵.png")},
		{wxT("經典拿鐵"), wxT("經典拿鐵.png")}, {wxT("紅茶"), wxT("紅茶.png")}, {wxT("柳橙汁"), wxT("柳橙汁.png")},
		{wxT("蘋果派"), wxT("蘋果派.png")}, {wxT("巧克力蛋糕"), wxT("巧克力蛋糕.png")}
	};

	for (const auto& it : items) {
		wxString fullPath = imgPath + it.file;
		if (wxFileExists(fullPath)) {
			// 載入圖片
			m_imageCache[it.name] = wxBitmap(fullPath, wxBITMAP_TYPE_PNG);

			// 若圖太大会自動縮小到 140x140
			if (m_imageCache[it.name].IsOk() && m_imageCache[it.name].GetWidth() > 140) {
				wxImage img = m_imageCache[it.name].ConvertToImage();
				img.Rescale(140, 140, wxIMAGE_QUALITY_HIGH);
				m_imageCache[it.name] = wxBitmap(img);
			}
		}
	}

	// *** 1.3 綁定事件 ***
	// 綁定結帳按鈕 (m_button2)
	m_button2->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCheckout, this);
	// 綁定分類按鈕
	m_button3->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCategoryClick, this);
	m_button4->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCategoryClick, this);
	m_button5->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnCategoryClick, this);
	// 綁定登出按鈕 (m_button1)
	m_button1->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainFrameLogic::OnLogout, this);
	// 綁定 ListCtrl 上的右鍵點擊事件
	m_listCtrl1->Bind(wxEVT_LIST_ITEM_RIGHT_CLICK, &MainFrameLogic::OnCartRightClick, this);

	// 【修正 Connect 事件類型】: 處理右鍵選單
	this->Connect(REMOVE_ITEM_BASE_ID, REMOVE_ITEM_BASE_ID + 9999, wxEVT_COMMAND_MENU_SELECTED,
		wxCommandEventHandler(MainFrameLogic::OnRemoveItem));

	// 應用程式啟動時：動態生成初始菜單 (主食)
	PopulateMenuPanel(wxT("主食"));

	// *** 1.4 綁定鍵盤熱鍵 (F1 結帳) ***
	wxAcceleratorEntry entries[1];
	entries[0].Set(wxACCEL_NORMAL, WXK_F1, m_button2->GetId());
	wxAcceleratorTable accel(1, entries);
	SetAcceleratorTable(accel);
}

// 析構函數：清理所有動態分配的 CartItem 指針
MainFrameLogic::~MainFrameLogic()
{
	for (CartItem* ptr : m_itemPointers) {
		delete ptr;
	}
}

// ------------------------------------
// (2) 實現事件處理函數
// ------------------------------------
void MainFrameLogic::OnItemClick(wxMouseEvent& event)
{
	wxPanel* clickedPanel = dynamic_cast<wxPanel*>(event.GetEventObject());
	if (!clickedPanel) return;

	// 取得儲存在 Panel ClientData 中的商品數據
	CartItem* itemData = static_cast<CartItem*>(clickedPanel->GetClientData());
	if (!itemData) return;

	wxString itemName = itemData->name;
	double itemPrice = itemData->price;

	bool found = false;
	for (auto& item : m_cartItems)
	{
		if (item.name == itemName)
		{
			item.quantity++;
			found = true;
			break;
		}
	}

	if (!found)
	{
		// 如果購物車中沒有，新增一項
		m_cartItems.push_back({ itemName, itemPrice, 1 });
	}

	UpdateCartUI();
	UpdateTotalUI();
}

void MainFrameLogic::OnCheckout(wxCommandEvent& event)
{
	if (m_cartItems.empty()) {
		wxMessageBox(wxT("購物車是空的，無法結帳。"), wxT("結帳錯誤"), wxOK | wxICON_EXCLAMATION);
		return;
	}

	double total = 0.0;
	for (const auto& item : m_cartItems)
	{
		total += item.price * item.quantity;
	}

	wxString msg = wxString::Format(wxT("成功結帳！\n總金額：$%.2f\n正在列印收據..."), total);
	wxMessageBox(msg, wxT("交易完成"), wxOK | wxICON_INFORMATION);

	ClearCart();
}

void MainFrameLogic::OnCategoryClick(wxCommandEvent& event)
{
	wxButton* clickedButton = dynamic_cast<wxButton*>(event.GetEventObject());
	if (!clickedButton) return;

	wxString category = clickedButton->GetLabel();
	PopulateMenuPanel(category);
}

void MainFrameLogic::OnLogout(wxCommandEvent& event)
{
	this->Close(true); // 關閉主視窗
}

// 處理 ListCtrl 上的右鍵點擊事件
void MainFrameLogic::OnCartRightClick(wxListEvent& event)
{
	long itemIndex = event.GetIndex();
	if (itemIndex == wxNOT_FOUND) {
		return;
	}

	// 將行索引編碼到 ID 中，以便在 OnRemoveItem 中識別
	int menuId = REMOVE_ITEM_BASE_ID + itemIndex;

	wxMenu menu;
	menu.Append(menuId, wxT("移除商品"));

	PopupMenu(&menu, event.GetPoint());
}

// 處理菜單點擊 (實際移除商品)
void MainFrameLogic::OnRemoveItem(wxCommandEvent& event)
{
	int menuId = event.GetId();
	if (menuId < REMOVE_ITEM_BASE_ID) {
		return;
	}

	// 解碼出行索引
	long indexToRemove = menuId - REMOVE_ITEM_BASE_ID;

	if (indexToRemove >= 0 && indexToRemove < static_cast<long>(m_cartItems.size()))
	{
		m_cartItems.erase(m_cartItems.begin() + indexToRemove);
		UpdateCartUI();
		UpdateTotalUI();
	}
}

// ------------------------------------
// (3) 實現購物車數據與 UI 更新函數
// ------------------------------------
void MainFrameLogic::UpdateCartUI()
{
	m_listCtrl1->DeleteAllItems();
	int row = 0;
	for (const auto& item : m_cartItems)
	{
		double subtotal = item.quantity * item.price;

		long index = m_listCtrl1->InsertItem(row, item.name);
		m_listCtrl1->SetItem(index, 1, wxString::Format(wxT("%d"), item.quantity));
		m_listCtrl1->SetItem(index, 2, wxString::Format(wxT("%.2f"), item.price));
		m_listCtrl1->SetItem(index, 3, wxString::Format(wxT("%.2f"), subtotal));
		row++;
	}
}

void MainFrameLogic::UpdateTotalUI()
{
	double total = 0.0;
	for (const auto& item : m_cartItems)
	{
		total += item.price * item.quantity;
	}

	// 假設 m_staticText9 是總計金額的顯示元件
	m_staticText9->SetLabel(wxString::Format(wxT("總計金額: $%.2f"), total));
	m_staticText9->Layout();
}

void MainFrameLogic::ClearCart()
{
	m_cartItems.clear();
	UpdateCartUI();
	UpdateTotalUI();
}

// ------------------------------------
// (4) 實現商品生成函數 (PopulateMenuPanel)
// ------------------------------------
void MainFrameLogic::PopulateMenuPanel(const wxString& category)
{
	wxGridSizer* gridSizer = dynamic_cast<wxGridSizer*>(m_scrolledWindow1->GetSizer());

	// 【修正 Sizer 缺失】如果 Sizer 不存在，手動創建並設置 (2 欄)
	if (!gridSizer)
	{
		gridSizer = new wxGridSizer(2, 0, 0); // 2 欄
		m_scrolledWindow1->SetSizer(gridSizer);
	}

	// 清除舊的商品
	gridSizer->Clear(true);

	// *** 釋放之前分配給 Panel 的 ClientData 記憶體 (關鍵的記憶體清理) ***
	for (CartItem* ptr : m_itemPointers) {
		delete ptr;
	}
	m_itemPointers.clear(); // 清空指針列表

	// *** 模擬數據庫/菜單數據 ***
	std::vector<CartItem> menuItems;
	if (category == wxT("主食")) {
		menuItems.push_back({ wxT("牛肉麵"), 180.0, 0 });
		menuItems.push_back({ wxT("排骨飯"), 120.0, 0 });
		menuItems.push_back({ wxT("義大利麵"), 200.0, 0 });
	}
	else if (category == wxT("飲料")) {
		menuItems.push_back({ wxT("經典拿鐵"), 75.0, 0 });
		menuItems.push_back({ wxT("紅茶"), 30.0, 0 });
		menuItems.push_back({ wxT("柳橙汁"), 65.0, 0 });
	}
	else if (category == wxT("甜點")) {
		menuItems.push_back({ wxT("蘋果派"), 50.0, 0 });
		menuItems.push_back({ wxT("巧克力蛋糕"), 90.0, 0 });
	}

	// 根據菜單數據動態創建新的商品卡片
	for (const auto& item : menuItems)
	{
		// 卡片 Panel
		wxPanel* itemPanel = new wxPanel(m_scrolledWindow1, wxID_ANY, wxDefaultPosition, wxSize(160, 200),
			wxBORDER_SIMPLE);
		itemPanel->SetBackgroundColour(wxColour(255, 255, 255));
		wxBoxSizer* panelSizer = new wxBoxSizer(wxVERTICAL);

		// 圖片或佔位符
		auto it = m_imageCache.find(item.name);
		if (it != m_imageCache.end() && it->second.IsOk()) {
			// 圖片
			wxStaticBitmap* bmp = new wxStaticBitmap(itemPanel, wxID_ANY, it->second);
			panelSizer->Add(bmp, 0, wxALIGN_CENTER | wxALL, 8);
		}
		else {
			// 沒圖片就顯示灰底+文字佔位符
			wxPanel* placeholder = new wxPanel(itemPanel, wxID_ANY, wxDefaultPosition, wxSize(140, 100));
			placeholder->SetBackgroundColour(wxColour(240, 240, 240));
			wxStaticText* noimg = new wxStaticText(placeholder, wxID_ANY, wxT("無圖片"),
				wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
			noimg->SetForegroundColour(*wxLIGHT_GREY);
			wxBoxSizer* phs = new wxBoxSizer(wxVERTICAL);
			phs->AddStretchSpacer();
			phs->Add(noimg, 0, wxALIGN_CENTER);
			phs->AddStretchSpacer();
			placeholder->SetSizer(phs);
			panelSizer->Add(placeholder, 0, wxALIGN_CENTER | wxALL, 8);
		}

		// 名稱
		wxStaticText* nameText = new wxStaticText(itemPanel, wxID_ANY, item.name,
			wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER_HORIZONTAL);
		nameText->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
		panelSizer->Add(nameText, 0, wxALIGN_CENTER | wxLEFT | wxRIGHT, 10);

		// 價格
		wxStaticText* priceText = new wxStaticText(itemPanel, wxID_ANY,
			wxString::Format(wxT("$%.0f"), item.price), wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER_HORIZONTAL);
		priceText->SetForegroundColour(wxColour(220, 50, 50));
		priceText->SetFont(wxFont(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
		panelSizer->Add(priceText, 0, wxALIGN_CENTER | wxBOTTOM, 10);

		itemPanel->SetSizerAndFit(panelSizer);
		itemPanel->Layout();

		// 綁定點擊與資料 (動態分配 CartItem 並儲存指標)
		CartItem* newItemPtr = new CartItem(item);
		itemPanel->SetClientData(newItemPtr);
		m_itemPointers.push_back(newItemPtr); // 儲存指標以便後續清理

		itemPanel->Bind(wxEVT_LEFT_DOWN, &MainFrameLogic::OnItemClick, this);
		gridSizer->Add(itemPanel, 0, wxALL, 8);
	}

	// (5) 調整滾動視窗與介面
	// 【修正：強制更新 Sizer 尺寸】
	gridSizer->Fit(m_scrolledWindow1);
	m_scrolledWindow1->SetVirtualSize(gridSizer->GetMinSize());
	m_scrolledWindow1->Layout();
	m_scrolledWindow1->Refresh();
	this->Layout();
}

// ------------------------------------
// (5) 實現應用程式入口 (main)
// ------------------------------------
bool MyApp::OnInit()
{
	// 初始化 wxWidgets 圖片處理器
	wxImage::AddHandler(new wxPNGHandler);

	MainFrameLogic* frame = new MainFrameLogic(NULL);
	frame->Show(true);
	return true;
}

// 啟動應用程式
wxIMPLEMENT_APP(MyApp);