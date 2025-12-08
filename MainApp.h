#ifndef MAINAPP_H
#define MAINAPP_H

// 引用 wxFormBuilder 產生的檔案 (不能動)
#include <wx/window.h>  // 解決 wxWindow 不完整
#include <wx/statbmp.h>  // 給 wxStaticBitmap 用
#include "demo.h"
#include <wx/string.h>
#include <vector>
#include <wx/longlong.h> 
#include <wx/app.h>     
#include <wx/event.h>   
#include <wx/menuitem.h> 
#include <wx/listctrl.h> // 確保 ListCtrl 的定義完整
#include <map>      // 給 std::map 用
#include <wx/bitmap.h>  // 給 wxBitmap 用

// =====================
// 購物車資料結構
// =====================
struct CartItem
{
	wxString name;
	double price;
	int quantity;
};

// =====================
// 邏輯類別 (繼承自 wxFormBuilder 產生的 MyFrame1)
// =====================
class MainFrameLogic : public MyFrame1
{
public:
	// 構造函數必須匹配父類
	MainFrameLogic(wxWindow* parent);
	// 析構函數（用於清理動態分配的 CartItem*）
	~MainFrameLogic();

private:
	// 靜態 ID
	static const int REMOVE_ITEM_BASE_ID = 6000;

	// 【新增】圖片快取，保證只載入一次，速度飛快
	std::map<wxString, wxBitmap> m_imageCache;

	// 購物車數據向量
	std::vector<CartItem> m_cartItems;

	// 存儲所有動態分配的 CartItem 指針，以便在析構時清理 (已修復重複定義錯誤)
	std::vector<CartItem*> m_itemPointers;


	// 實作事件處理函數
	void PopulateMenuPanel(const wxString& category);
	void OnItemClick(wxMouseEvent& event);
	void OnCategoryClick(wxCommandEvent& event);
	void OnCheckout(wxCommandEvent& event);

	// 【修正】添加 OnLogout 聲明
	void OnLogout(wxCommandEvent& event);

	// 菜單右鍵移除商品事件
	void OnCartRightClick(wxListEvent& event);
	void OnRemoveItem(wxCommandEvent& event);

	// UI 輔助函數
	void UpdateCartUI();
	void UpdateTotalUI();
	void ClearCart();
};

// =====================
// 應用程式入口
// =====================
class MyApp : public wxApp
{
public:
	virtual bool OnInit();
};

#endif // MAINAPP_H