#ifndef MAINAPP_H
#define MAINAPP_H

#include <wx/wx.h>
#include <wx/listctrl.h>
#include <map>
#include <vector>

// 引用 wxFormBuilder 生成的基類
#include "demo.h"
#include "MyProjectBase.h"

struct CartItem {
    wxString name;
    double price;
    int quantity;
};

// --- 支付掃描/感應視窗 ---
class ScanCardDialog : public wxDialog {
public:
    ScanCardDialog(wxWindow* parent);
};

// --- 付款與優惠券對話框 ---
class PaymentDialog : public wxDialog {
public:
    PaymentDialog(wxWindow* parent, double originalTotal, const std::vector<CartItem>& items);

private:
    double m_originalTotal;
    double m_finalTotal;
    const std::vector<CartItem*>& m_itemPointers; // 修正參考
    const std::vector<CartItem>& m_items;

    wxTextCtrl* m_couponInput;
    wxStaticText* m_priceLabel;
    wxChoice* m_payMethod;

    void OnApplyCoupon(wxCommandEvent& event);
    void OnConfirm(wxCommandEvent& event);
};

// --- 入口選擇畫面 (EntryFrame) ---
class EntryFrame : public EntryFrameBase {
public:
    EntryFrame(wxWindow* parent);
private:
    // 修正：必須與 EntryFrameBase 內的虛擬函數名稱完全一致 (OnDineInClicked / OnTakeOutClicked)
    void OnDineInClicked(wxCommandEvent& event) override;
    void OnTakeOutClicked(wxCommandEvent& event) override;

    void OnNextStep(wxCommandEvent& event);
    void OnBackClicked(wxCommandEvent& event);
    void StartPOS(const wxString& orderType, const wxString& tableNo);
    void HideTablePanelAndControls();
};

// --- POS 主系統邏輯 (MainFrameLogic) ---
class MainFrameLogic : public MyFrame1 {
public:
    MainFrameLogic(wxWindow* parent, const wxString& orderType, const wxString& tableNo);
    ~MainFrameLogic();

private:
    static const int REMOVE_ITEM_BASE_ID = 6000;
    wxString m_orderType;
    wxString m_tableNo;

    std::map<wxString, wxBitmap> m_imageCache;
    std::vector<CartItem> m_cartItems;
    std::vector<CartItem*> m_itemPointers;

    void InitImageCache();
    void PopulateMenuPanel(const wxString& category);
    void OnItemClick(wxMouseEvent& event);
    void OnCategoryClick(wxCommandEvent& event);
    void OnCheckout(wxCommandEvent& event);
    void OnLogout(wxCommandEvent& event);
    void OnCartRightClick(wxListEvent& event);
    void OnRemoveItem(wxCommandEvent& event);

    void UpdateCartUI();
    void UpdateTotalUI();
    void ClearCart(); // 確保此處有宣告
};

class MyApp : public wxApp {
public:
    virtual bool OnInit() override; // 確保有 override
};

#endif