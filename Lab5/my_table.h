#pragma once
#include <windows.h>
#include <vector>

#ifndef IDD_MYTABLE_DIALOG
#define IDD_MYTABLE_DIALOG 201
#endif

#ifndef IDC_MYTABLE_LIST
#define IDC_MYTABLE_LIST 202
#endif

#ifndef IDC_MYTABLE_CLOSE
#define IDC_MYTABLE_CLOSE 203
#endif

class MyTable {
private:
    struct RowItem {
        wchar_t name[64] = L"";
        long x1 = 0;
        long y1 = 0;
        long x2 = 0;
        long y2 = 0;
    };

    std::vector<RowItem> rows;

    HWND hDlg = nullptr;
    HWND hOwner = nullptr;
    HINSTANCE hInst = nullptr;

    MyTable();
    ~MyTable();
    MyTable(const MyTable&) = delete;
    MyTable& operator=(const MyTable&) = delete;

    void RefreshListBox();
    static INT_PTR CALLBACK DlgProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam);

public:
    static MyTable& getInstance();

    void Show(HWND owner, HINSTANCE instance);
    void Close();
    void Toggle(HWND owner, HINSTANCE instance);
    bool IsOpen() const { return hDlg != nullptr; }

    void Add(const wchar_t* name, long x1, long y1, long x2, long y2);
    void Clear();
};