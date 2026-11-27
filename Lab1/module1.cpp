#include "module1.h"
#include "module1.rh"
#include <cwchar>

namespace {
    wchar_t g_selectedGroup[128] = L"";
    bool g_hasResult = false;
}

static INT_PTR CALLBACK Work1DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
    {
        HWND hList = GetDlgItem(hDlg, IDC_GROUP_LIST);
        const wchar_t* groups[] = {
            L"IM-51", L"IM-52", L"IM-53", L"IM-54", L"IM-55"
        };
        for (const wchar_t* g : groups)
        {
            SendMessageW(hList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(g));
        }
        int idx54 = static_cast<int>(SendMessageW(hList, LB_FINDSTRINGEXACT, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(L"ІМ-54")));
        SendMessageW(hList, LB_SETCURSEL, (idx54 != LB_ERR) ? idx54 : 0, 0);
        return TRUE;
    }

    case WM_COMMAND:
    {
        WORD id = LOWORD(wParam);
        WORD code = HIWORD(wParam);

        if (id == IDC_GROUP_LIST && code == LBN_DBLCLK)
        {
            id = IDOK;
        }

        if (id == IDOK)
        {
            HWND hList = GetDlgItem(hDlg, IDC_GROUP_LIST);
            LRESULT sel = SendMessageW(hList, LB_GETCURSEL, 0, 0);
            if (sel != LB_ERR)
            {
                wchar_t buf[128] = { 0 };
                SendMessageW(hList, LB_GETTEXT, static_cast<WPARAM>(sel), reinterpret_cast<LPARAM>(buf));
                wcscpy_s(g_selectedGroup, buf);
                g_hasResult = true;
            }
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (id == IDCANCEL)
        {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    }
    return FALSE;
}

void RunWork1(HWND hParent, HINSTANCE hInst)
{
    DialogBoxParamW(hInst, MAKEINTRESOURCEW(IDD_WORK1_DLG), hParent, Work1DlgProc, 0);
}

BOOL GetWork1Result(wchar_t* outBuf, size_t maxLen)
{
    if (!outBuf || maxLen == 0 || !g_hasResult)
        return FALSE;
    wcscpy_s(outBuf, maxLen, g_selectedGroup);
    return TRUE;
}