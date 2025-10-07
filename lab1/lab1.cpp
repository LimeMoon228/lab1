// lab1.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "lab1.h"
#include <string>

#define MAX_LOADSTRING 100
#define CLASS_NAME L"czVolodenkovFariga"

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szVolodenkovFariga[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

//------------------------------------------
// Точка входу у додаток
//------------------------------------------
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB1, szVolodenkovFariga, MAX_LOADSTRING);

    // Реєстрація класу вікна
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_LAB1));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
//------------------------------------------
// Реєстрація класу вікна
//------------------------------------------
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    // Оновлення вікна при зміні вертикального розміру
    wcex.style          = CS_VREDRAW;
    //-------------------------------------

    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;

    // Іконка: тип IDI_QUESTION
    wcex.hIcon          = LoadIcon(nullptr, IDI_QUESTION);

    // Курсор: тип IDC_CROSS
    wcex.hCursor = LoadCursor(nullptr, IDC_CROSS);

    // Колір фону: сірий
    wcex.hbrBackground  = (HBRUSH)CreateSolidBrush(RGB(128, 128, 128));

    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB1);

    // Ім'я класу
    wcex.lpszClassName  = CLASS_NAME;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
//------------------------------------------
// Ініціалізація головного вікна
//------------------------------------------
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   // Стиль вікна . Позиція . Розміри
   HWND hWnd = CreateWindowW(
       CLASS_NAME,
       szTitle,
       WS_OVERLAPPEDWINDOW, // (включає системне меню)
       150, 200, 480, 500,
       nullptr, 
       nullptr, 
       hInstance, 
       nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//

//------------------------------------------
// Основна функція обробки повідомлень
//------------------------------------------
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            
            //------------------------------
            // Отримання висоти поля вводу у міліметрах
            //------------------------------
            HDC hdcScreen = GetDC(NULL);
            int deviceHeightMM = GetDeviceCaps(hdcScreen, VERTSIZE);
            ReleaseDC(NULL, hdcScreen);

            //------------------------------
            // Отримання міжрядкової відстані шрифту
            //------------------------------
            TEXTMETRIC tm{};
            GetTextMetrics(hdc, &tm);
            int lineSpacing = tm.tmHeight + tm.tmExternalLeading;

            // Формування тексту для відображення

            std::wstring info =
                L"Висота поля виводу: " + std::to_wstring(deviceHeightMM) + L" mm\n" +
                L"Міжрядкова відстань: " + std::to_wstring(lineSpacing);

            RECT rect;
            GetClientRect(hWnd, &rect);
            DrawText(hdc, info.c_str(), -1, &rect, DT_LEFT | DT_TOP | DT_WORDBREAK);

            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
