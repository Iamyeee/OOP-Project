#include "module2.h"
#include "module2.rh"
#include <cwchar>

namespace {
    wchar_t g_enteredText[256] = L"";
    bool g_hasResult = false;
}

static INT_PTR CALLBACK Work2DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
    {
        HWND hEdit = GetDlgItem(hDlg, IDC_TEXT_EDIT);
        SendMessageW(hEdit, EM_SETLIMITTEXT, 255, 0);
        if (g_hasResult)
        {
            SetWindowTextW(hEdit, g_enteredText);
        }
        SetFocus(hEdit);
        return FALSE;
    }

    case WM_COMMAND:
    {
        WORD id = LOWORD(wParam);
        if (id == IDOK)
        {
            wchar_t buf[256] = { 0 };
            GetDlgItemTextW(hDlg, IDC_TEXT_EDIT, buf, 256);
            wcscpy_s(g_enteredText, buf);
            g_hasResult = true;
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

void RunWork2(HWND hParent, HINSTANCE hInst)
{
    DialogBoxParamW(hInst, MAKEINTRESOURCEW(IDD_WORK2_DLG), hParent, Work2DlgProc, 0);
}

BOOL GetWork2Result(wchar_t* outBuf, size_t maxLen)
{
    if (!outBuf || maxLen == 0 || !g_hasResult)
        return FALSE;
    wcscpy_s(outBuf, maxLen, g_enteredText);
    return TRUE;
}