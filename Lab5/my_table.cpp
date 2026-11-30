#include "my_table.h"
#include <cstdio>
#include <cwchar>

MyTable::MyTable() {
    rows.reserve(32);
}

MyTable::~MyTable() {
    Close();
}

MyTable& MyTable::getInstance() {
    static MyTable instance;
    return instance;
}

void MyTable::RefreshListBox() {
    if (!hDlg) return;
    HWND hList = GetDlgItem(hDlg, IDC_MYTABLE_LIST);
    if (!hList) return;

    SendMessageW(hList, LB_RESETCONTENT, 0, 0);
    wchar_t line[256];
    for (const RowItem& item : rows) {
        swprintf_s(
            line,
            L"%-18ls | %5ld | %5ld | %5ld | %5ld",
            item.name,
            item.x1,
            item.y1,
            item.x2,
            item.y2
        );
        SendMessageW(hList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(line));
    }

    if (!rows.empty()) {
        SendMessageW(hList, LB_SETTOPINDEX, static_cast<WPARAM>(rows.size() - 1), 0);
    }
}

void MyTable::Toggle(HWND owner, HINSTANCE instance) {
    if (hDlg) {
        Close();
    } else {
        Show(owner, instance);
    }
}

void MyTable::Show(HWND owner, HINSTANCE instance) {
    hOwner = owner;
    hInst = instance ? instance : GetModuleHandleW(nullptr);

    if (hDlg) {
        ShowWindow(hDlg, SW_SHOW);
        SetForegroundWindow(hDlg);
        return;
    }

    hDlg = CreateDialogParamW(
        hInst,
        MAKEINTRESOURCEW(IDD_MYTABLE_DIALOG),
        hOwner,
        DlgProc,
        reinterpret_cast<LPARAM>(this)
    );

    if (hDlg) {
        ShowWindow(hDlg, SW_SHOW);
        RefreshListBox();
    }
}

void MyTable::Close() {
    if (hDlg) {
        HWND target = hDlg;
        hDlg = nullptr;
        DestroyWindow(target);
    }
}

void MyTable::Add(const wchar_t* name, long x1, long y1, long x2, long y2) {
    RowItem item;
    wcsncpy_s(item.name, name ? name : L"\u0424\u0456\u0433\u0443\u0440\u0430", _TRUNCATE);
    item.x1 = x1;
    item.y1 = y1;
    item.x2 = x2;
    item.y2 = y2;

    rows.push_back(item);

    if (hDlg) {
        HWND hList = GetDlgItem(hDlg, IDC_MYTABLE_LIST);
        if (hList) {
            wchar_t line[256];
            swprintf_s(
                line,
                L"%-18ls | %5ld | %5ld | %5ld | %5ld",
                item.name,
                item.x1,
                item.y1,
                item.x2,
                item.y2
            );
            SendMessageW(hList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(line));
            SendMessageW(hList, LB_SETTOPINDEX, static_cast<WPARAM>(rows.size() - 1), 0);
        }
    }
}

void MyTable::Clear() {
    rows.clear();
    if (hDlg) {
        HWND hList = GetDlgItem(hDlg, IDC_MYTABLE_LIST);
        if (hList) {
            SendMessageW(hList, LB_RESETCONTENT, 0, 0);
        }
    }
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hwndDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    MyTable* self = reinterpret_cast<MyTable*>(GetWindowLongPtrW(hwndDlg, GWLP_USERDATA));

    switch (msg) {
    case WM_INITDIALOG: {
        self = reinterpret_cast<MyTable*>(lParam);
        SetWindowLongPtrW(hwndDlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));

        HFONT hFixed = CreateFontW(
            -14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas"
        );
        if (hFixed) {
            HWND hList = GetDlgItem(hwndDlg, IDC_MYTABLE_LIST);
            if (hList) {
                SendMessageW(hList, WM_SETFONT, reinterpret_cast<WPARAM>(hFixed), TRUE);
            }
        }
        if (self) {
            self->RefreshListBox();
        }
        return TRUE;
    }

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_MYTABLE_CLOSE || LOWORD(wParam) == IDCANCEL) {
            if (self) {
                self->Close();
            } else {
                DestroyWindow(hwndDlg);
            }
            return TRUE;
        }
        break;

    case WM_SYSCOMMAND:
        if ((wParam & 0xFFF0) == SC_CLOSE) {
            if (self) {
                self->Close();
            } else {
                DestroyWindow(hwndDlg);
            }
            return TRUE;
        }
        break;

    case WM_DESTROY: {
        HWND hList = GetDlgItem(hwndDlg, IDC_MYTABLE_LIST);
        if (hList) {
            HFONT hFont = reinterpret_cast<HFONT>(SendMessageW(hList, WM_GETFONT, 0, 0));
            if (hFont) {
                DeleteObject(hFont);
            }
        }
        if (self && self->hDlg == hwndDlg) {
            self->hDlg = nullptr;
        }
        return TRUE;
    }
    }
    return FALSE;
}