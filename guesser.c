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
HFONT hFont;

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
            SetWindowPos(hwnd, NULL, 0, 0, 420, 300, SWP_NOMOVE | SWP_NOZORDER);
        } else {
            ShowWindow(hBtnReset, SW_HIDE);
            SetWindowPos(hwnd, NULL, 0, 0, 420, 260, SWP_NOMOVE | SWP_NOZORDER);
        }
    } else {
        _sntprintf(buffer, 64, _T("-"));
        ShowWindow(hBtnReset, SW_HIDE);
        SetWindowPos(hwnd, NULL, 0, 0, 420, 260, SWP_NOMOVE | SWP_NOZORDER);
    }
    SetWindowText(hStaticGuess, buffer);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            // ... (font and labels creation same as before)
            hFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, 
                               DEFAULT_PITCH | FF_SWISS, _T("Segoe UI"));

            // Labels
            HWND hLabelMin = CreateWindow(_T("STATIC"), _T("Min"), WS_VISIBLE | WS_CHILD | SS_CENTER, 
                          50, 20, 120, 20, hwnd, NULL, NULL, NULL);
            HWND hLabelMax = CreateWindow(_T("STATIC"), _T("Max"), WS_VISIBLE | WS_CHILD | SS_CENTER, 
                          240, 20, 120, 20, hwnd, NULL, NULL, NULL);
            SendMessage(hLabelMin, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hLabelMax, WM_SETFONT, (WPARAM)hFont, TRUE);

            // Inputs
            hEditMin = CreateWindow(_T("EDIT"), _T("1"), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_CENTER, 
                          50, 45, 120, 25, hwnd, (HMENU)ID_EDIT_MIN, NULL, NULL);
            CreateWindow(_T("STATIC"), _T("-"), WS_VISIBLE | WS_CHILD | SS_CENTER, 
                          170, 48, 70, 20, hwnd, NULL, NULL, NULL);
            hEditMax = CreateWindow(_T("EDIT"), _T("9999"), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_CENTER, 
                          240, 45, 120, 25, hwnd, (HMENU)ID_EDIT_MAX, NULL, NULL);
            SendMessage(hEditMin, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hEditMax, WM_SETFONT, (WPARAM)hFont, TRUE);

            // Recommend Button
            hBtnRecommend = CreateWindow(_T("BUTTON"), _T("Recommend"), WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 
                          130, 90, 150, 35, hwnd, (HMENU)ID_BTN_RECOMMEND, NULL, NULL);
            SendMessage(hBtnRecommend, WM_SETFONT, (WPARAM)hFont, TRUE);

            // Reset Button (Hidden by default)
            hBtnReset = CreateWindow(_T("BUTTON"), _T("Reset"), WS_CHILD | BS_PUSHBUTTON, 
                          150, 210, 120, 30, hwnd, (HMENU)ID_BTN_RESET, NULL, NULL);
            SendMessage(hBtnReset, WM_SETFONT, (WPARAM)hFont, TRUE);

            // Multi-line Buttons (Greater/Less)
            hBtnGreater = CreateWindow(_T("BUTTON"), _T(">\nGreater"), WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | BS_MULTILINE, 
                          20, 150, 90, 50, hwnd, (HMENU)ID_BTN_GREATER, NULL, NULL);
            
            hStaticGuess = CreateWindow(_T("STATIC"), _T("-"), WS_VISIBLE | WS_CHILD | SS_CENTER | SS_CENTERIMAGE | WS_BORDER, 
                          115, 155, 180, 40, hwnd, (HMENU)ID_STATIC_GUESS, NULL, NULL);
            
            hBtnLess = CreateWindow(_T("BUTTON"), _T("<\nLess"), WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | BS_MULTILINE, 
                          300, 150, 90, 50, hwnd, (HMENU)ID_BTN_LESS, NULL, NULL);

            SendMessage(hBtnGreater, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hStaticGuess, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hBtnLess, WM_SETFONT, (WPARAM)hFont, TRUE);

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
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, _T("Binary Search Guesser"),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 420, 260,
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
