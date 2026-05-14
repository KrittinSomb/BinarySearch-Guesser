#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <tchar.h>

// Control IDs
#define ID_EDIT_MIN 101
#define ID_EDIT_MAX 102
#define ID_BTN_RECOMMEND 103
#define ID_BTN_GREATER 104
#define ID_BTN_LESS 105
#define ID_STATIC_GUESS 106
#define ID_BTN_RESET 107

// Global state
long long current_min = 0;
long long current_max = 0;
long long current_guess = 0;
int search_active = 0;

// Handles
HWND hEditMin, hEditMax, hBtnRecommend, hBtnGreater, hBtnLess, hStaticGuess, hBtnReset;
HFONT hFont, hFontBtn, hFontLarge;

// Colors & Brushes
COLORREF bg_color = RGB(18, 18, 18);
COLORREF fg_color = RGB(220, 220, 220);
COLORREF edit_bg_color = RGB(40, 40, 40);
COLORREF edit_fg_color = RGB(255, 255, 255);
HBRUSH hBgBrush = NULL;
HBRUSH hEditBgBrush = NULL;

void UpdateGuessDisplay(HWND hwnd) {
    TCHAR buffer[64];
    if (search_active) {
        if ((current_min + current_max) % 2 != 0) {
            long long low = (current_min + current_max) / 2;
            _sntprintf(buffer, 64, _T("%lld or %lld"), low, low + 1);
        } else {
            _sntprintf(buffer, 64, _T("%lld"), current_guess);
        }
        
        // Sync Edit boxes with current range
        TCHAR range_buf[32];
        _sntprintf(range_buf, 32, _T("%lld"), current_min);
        SetWindowText(hEditMin, range_buf);
        _sntprintf(range_buf, 32, _T("%lld"), current_max);
        SetWindowText(hEditMax, range_buf);

        // Show Reset button only when found (Min == Max)
        if (current_min == current_max) {
            ShowWindow(hBtnReset, SW_SHOW);
            ShowWindow(hBtnGreater, SW_HIDE);
            ShowWindow(hBtnLess, SW_HIDE);
            SetWindowPos(hwnd, NULL, 0, 0, 500, 360, SWP_NOMOVE | SWP_NOZORDER);
        } else {
            ShowWindow(hBtnReset, SW_HIDE);
            ShowWindow(hBtnGreater, SW_SHOW);
            ShowWindow(hBtnLess, SW_SHOW);
            SetWindowPos(hwnd, NULL, 0, 0, 500, 290, SWP_NOMOVE | SWP_NOZORDER);
        }
    } else {
        _sntprintf(buffer, 64, _T("-"));
        ShowWindow(hBtnReset, SW_HIDE);
        ShowWindow(hBtnGreater, SW_SHOW);
        ShowWindow(hBtnLess, SW_SHOW);
        SetWindowPos(hwnd, NULL, 0, 0, 500, 290, SWP_NOMOVE | SWP_NOZORDER);
    }
    SetWindowText(hStaticGuess, buffer);
}

// Function to darken a color slightly
COLORREF DarkenColor(COLORREF color) {
    int r = GetRValue(color) * 0.7;
    int g = GetGValue(color) * 0.7;
    int b = GetBValue(color) * 0.7;
    return RGB(r, g, b);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            hBgBrush = CreateSolidBrush(bg_color);
            hEditBgBrush = CreateSolidBrush(edit_bg_color);

            hFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, 
                               DEFAULT_PITCH | FF_SWISS, _T("Segoe UI"));
            hFontBtn = CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, 
                               DEFAULT_PITCH | FF_SWISS, _T("Segoe UI"));
            hFontLarge = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, 
                               DEFAULT_PITCH | FF_SWISS, _T("Segoe UI"));

            // Labels
            HWND hLabelMin = CreateWindow(_T("STATIC"), _T("MINIMUM"), WS_VISIBLE | WS_CHILD | SS_CENTER, 
                          60, 20, 150, 25, hwnd, NULL, NULL, NULL);
            HWND hLabelMax = CreateWindow(_T("STATIC"), _T("MAXIMUM"), WS_VISIBLE | WS_CHILD | SS_CENTER, 
                          270, 20, 150, 25, hwnd, NULL, NULL, NULL);
            SendMessage(hLabelMin, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hLabelMax, WM_SETFONT, (WPARAM)hFont, TRUE);

            // Inputs
            hEditMin = CreateWindow(_T("EDIT"), _T("1"), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_CENTER, 
                          60, 50, 150, 45, hwnd, (HMENU)ID_EDIT_MIN, NULL, NULL);
            HWND hDash = CreateWindow(_T("STATIC"), _T("-"), WS_VISIBLE | WS_CHILD | SS_CENTER, 
                          210, 50, 60, 45, hwnd, NULL, NULL, NULL);
            hEditMax = CreateWindow(_T("EDIT"), _T("9999"), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_CENTER, 
                          270, 50, 150, 45, hwnd, (HMENU)ID_EDIT_MAX, NULL, NULL);
            SendMessage(hEditMin, WM_SETFONT, (WPARAM)hFontLarge, TRUE);
            SendMessage(hDash, WM_SETFONT, (WPARAM)hFontLarge, TRUE);
            SendMessage(hEditMax, WM_SETFONT, (WPARAM)hFontLarge, TRUE);

            // Recommend Button
            hBtnRecommend = CreateWindow(_T("BUTTON"), _T("RECOMMEND"), WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 
                          140, 110, 200, 45, hwnd, (HMENU)ID_BTN_RECOMMEND, NULL, NULL);

            // Left (Less) Button
            hBtnLess = CreateWindow(_T("BUTTON"), _T("<\nLESS"), WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 
                          30, 175, 120, 60, hwnd, (HMENU)ID_BTN_LESS, NULL, NULL);
            
            // Middle (Guess Text)
            hStaticGuess = CreateWindow(_T("STATIC"), _T("-"), WS_VISIBLE | WS_CHILD | SS_CENTER | SS_CENTERIMAGE, 
                          160, 175, 160, 60, hwnd, (HMENU)ID_STATIC_GUESS, NULL, NULL);
            
            // Right (Greater) Button
            hBtnGreater = CreateWindow(_T("BUTTON"), _T(">\nGREATER"), WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 
                          330, 175, 120, 60, hwnd, (HMENU)ID_BTN_GREATER, NULL, NULL);

            // Reset Button (Hidden by default)
            hBtnReset = CreateWindow(_T("BUTTON"), _T("RESTART"), WS_CHILD | BS_OWNERDRAW, 
                          175, 250, 130, 45, hwnd, (HMENU)ID_BTN_RESET, NULL, NULL);

            SendMessage(hStaticGuess, WM_SETFONT, (WPARAM)hFontLarge, TRUE);

            break;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            SetBkColor(hdc, edit_bg_color);
            SetTextColor(hdc, edit_fg_color);
            return (LRESULT)hEditBgBrush;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            HWND hCtl = (HWND)lParam;
            SetBkMode(hdc, TRANSPARENT);
            
            if (hCtl == hStaticGuess) {
                SetTextColor(hdc, RGB(187, 134, 252)); // Purple accent for current guess
            } else {
                SetTextColor(hdc, fg_color);
            }
            return (LRESULT)hBgBrush;
        }
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT pdis = (LPDRAWITEMSTRUCT)lParam;
            if (pdis->CtlType == ODT_BUTTON) {
                HDC hdc = pdis->hDC;
                RECT rect = pdis->rcItem;
                int wmId = pdis->CtlID;
                
                COLORREF btnColor = RGB(187, 134, 252); // Recommend (Purple)
                if (wmId == ID_BTN_RESET) btnColor = RGB(207, 102, 121); // Reset (Pink)
                else if (wmId == ID_BTN_GREATER) btnColor = RGB(3, 218, 198); // Teal
                else if (wmId == ID_BTN_LESS) btnColor = RGB(255, 183, 77); // Orange
                
                if (pdis->itemState & ODS_SELECTED) {
                    btnColor = DarkenColor(btnColor);
                }

                // Fill background to clean up corners before drawing rounded rect
                FillRect(hdc, &rect, hBgBrush);

                HBRUSH hBrush = CreateSolidBrush(btnColor);
                HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
                HPEN hPen = CreatePen(PS_SOLID, 1, btnColor);
                HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

                RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, 15, 15);

                SelectObject(hdc, hOldBrush);
                SelectObject(hdc, hOldPen);
                DeleteObject(hBrush);
                DeleteObject(hPen);

                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(18, 18, 18)); // Dark text for bright buttons
                
                TCHAR btnText[64];
                GetWindowText(pdis->hwndItem, btnText, 64);
                
                HFONT hOldFont = (HFONT)SelectObject(hdc, hFontBtn);
                
                // Calculate height of multiline text and center vertically
                RECT textRect = rect;
                DrawText(hdc, btnText, -1, &textRect, DT_CALCRECT | DT_CENTER);
                int textHeight = textRect.bottom - textRect.top;
                textRect = rect;
                textRect.top = rect.top + (rect.bottom - rect.top - textHeight) / 2;
                textRect.bottom = textRect.top + textHeight;

                DrawText(hdc, btnText, -1, &textRect, DT_CENTER);
                
                SelectObject(hdc, hOldFont);

                return TRUE;
            }
            break;
        }
        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            if (wmId == ID_BTN_RECOMMEND) {
                TCHAR min_buf[32], max_buf[32];
                GetWindowText(hEditMin, min_buf, 32);
                GetWindowText(hEditMax, max_buf, 32);
                current_min = _tstoi64(min_buf);
                current_max = _tstoi64(max_buf);
                if (current_min <= current_max) {
                    current_guess = (current_min + current_max) / 2;
                    search_active = 1;
                } else {
                    search_active = 0;
                    MessageBox(hwnd, _T("Min cannot be greater than Max"), _T("Error"), MB_OK | MB_ICONERROR);
                }
                UpdateGuessDisplay(hwnd);
            } else if (wmId == ID_BTN_RESET) {
                SetWindowText(hEditMin, _T("1"));
                SetWindowText(hEditMax, _T("9999"));
                search_active = 0;
                UpdateGuessDisplay(hwnd);
            } else if (wmId == ID_BTN_GREATER) {
                if (search_active && current_min < current_max) {
                    current_min = current_guess + 1;
                    current_guess = (current_min + current_max) / 2;
                    UpdateGuessDisplay(hwnd);
                }
            } else if (wmId == ID_BTN_LESS) {
                if (search_active && current_min < current_max) {
                    current_max = current_guess - 1;
                    current_guess = (current_min + current_max) / 2;
                    UpdateGuessDisplay(hwnd);
                }
            }
            break;
        }
        case WM_DESTROY:
            if (hBgBrush) DeleteObject(hBgBrush);
            if (hEditBgBrush) DeleteObject(hEditBgBrush);
            if (hFont) DeleteObject(hFont);
            if (hFontBtn) DeleteObject(hFontBtn);
            if (hFontLarge) DeleteObject(hFontLarge);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const TCHAR CLASS_NAME[] = _T("BinarySearchGuesserClass");

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(RGB(18, 18, 18)); // Set background color
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, _T("Binary Search Guesser"),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 290,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
