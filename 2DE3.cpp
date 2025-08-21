// 2DE3.cpp : 定义应用程序的入口点。
//
#include <thread>
#include <chrono>
#include "framework.h"
#include "2DE3.h"
#include "ResBase.h"
#include "box2d_session.h"

#define MAX_LOADSTRING 100

#define SCALE_TEXT_STATIC 1000
#define STATUS_BOTTOM 1001
#define TOOLS_LIST 1002

// 全局变量:
HINSTANCE hInst;                                // 当前实例
WCHAR szTitle[MAX_LOADSTRING];                  // 标题栏文本
WCHAR szWindowClass[MAX_LOADSTRING];            // 主窗口类名

B2DSession g_B2DSession;
D2D_ENGINE DrawEn;

POINT lMouseDownp, lMouseUpp;
bool isDragging = false;


float flush_fre = 10.0f;
bool g_Quit = false;
float size_rate = 1.0f;
POINT cur_point, dragging_p;
int left_size = 300;

void B2D_Step()
{
    dragging_p.x = 0;
    dragging_p.y = 0;
    while (!g_Quit)
    {
        std::chrono::time_point<std::chrono::high_resolution_clock> start = std::chrono::high_resolution_clock::now();
        g_B2DSession.Step();
        DrawEn.GetResP(STATUS_BOTTOM)->SetText(std::to_wstring(size_rate), 0);
        DrawEn.GetResP(STATUS_BOTTOM)->SetText(std::to_wstring(flush_fre) + L" Hz", 1);
        DrawEn.FlushWholeBox2D(g_B2DSession.m_world, cur_point, size_rate, dragging_p);

        std::chrono::time_point<std::chrono::high_resolution_clock> end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;

        int ms_left = (1000 / flush_fre - (int)duration.count());
        if (ms_left > 0)
        {
            Sleep(ms_left);
        }
    }
}

// 此代码模块中包含的函数的前向声明:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 在此处放置代码。

    // 初始化全局字符串
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MY2DE3, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 执行应用程序初始化:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MY2DE3));

    MSG msg;
    g_B2DSession.add_test();
    std::thread b2d_step(B2D_Step);

    // 主消息循环:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    b2d_step.join();
    return (int)msg.wParam;
}



//
//  函数: MyRegisterClass()
//
//  目标: 注册窗口类。
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MY2DE3));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MY2DE3);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   函数: InitInstance(HINSTANCE, int)
//
//   目标: 保存实例句柄并创建主窗口
//
//   注释:
//
//        在此函数中，我们在全局变量中保存实例句柄并
//        创建和显示主程序窗口。
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // 将实例句柄存储在全局变量中

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    if (FAILED(DrawEn.Initialize(hWnd)))
    {
        return FALSE;
    }

    RECT rc;
    GetClientRect(hWnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    cur_point.x = width / 2;
    cur_point.y = height / 2;


    DrawEn.PushRes(STATUS_BAR, STATUS_BOTTOM, L"", { 0, height - 30, 300, height });
    DrawEn.PushRes(TREE_LIST, TOOLS_LIST, L"", { 5,0, 305, 400 });
    DrawEn.GetTreeListP(TOOLS_LIST)->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    DrawEn.GetTreeListP(TOOLS_LIST)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    DrawEn.GetTreeListP(TOOLS_LIST)->PushDataToTreeE(0, 1, L"FORCE");
    DrawEn.GetTreeListP(TOOLS_LIST)->PushDataToTreeE(1, 101, L"line");
    DrawEn.GetTreeListP(TOOLS_LIST)->PushDataToTreeE(1, 102, L"point");
    DrawEn.GetTreeListP(TOOLS_LIST)->PushDataToTreeE(0, 2, L"BODY");
    DrawEn.GetTreeListP(TOOLS_LIST)->PushDataToTreeE(2, 201, L"circle");
    DrawEn.GetTreeListP(TOOLS_LIST)->PushDataToTreeE(2, 202, L"rectangle");

    return TRUE;
}

//
//  函数: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  目标: 处理主窗口的消息。
//
//  WM_COMMAND  - 处理应用程序菜单
//  WM_PAINT    - 绘制主窗口
//  WM_DESTROY  - 发送退出消息并返回
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // 分析菜单选择:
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
        // TODO: 在此处添加使用 hdc 的任何绘图代码...
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_SIZE:
    {
        UINT width = LOWORD(lParam);
        UINT height = HIWORD(lParam);
        DrawEn.ResizeWindows(width, height);
    }
    break;
    case WM_MOUSEWHEEL:
    {
        int zDelta = GET_WHEEL_DELTA_WPARAM(wParam);
        cur_point.x = (int)(short)LOWORD(lParam);
        cur_point.y = (int)(short)HIWORD(lParam);
        ScreenToClient(hWnd, &cur_point);
        if (zDelta > 0)
        {
            size_rate = size_rate * 1.414;
        }
        else if (zDelta < 0)
        {
            size_rate = size_rate / 1.414;
        }
        return 0;
    }
    break;
    case WM_MOUSEMOVE:
    {
        POINT pt;
        pt.x = (int)(short)LOWORD(lParam);
        pt.y = (int)(short)HIWORD(lParam);

        if (isDragging)
        {
            dragging_p.x = pt.x - lMouseDownp.x;
            dragging_p.y = pt.y - lMouseDownp.y;
        }
        break;
    }
    case WM_LBUTTONDOWN: {
        lMouseDownp.x = LOWORD(lParam);
        lMouseDownp.y = HIWORD(lParam);

        isDragging = true;
        break;
    }
    case WM_LBUTTONUP: {
        if (isDragging)
        {
            isDragging = false;
            dragging_p.x = dragging_p.x / size_rate;
            dragging_p.y = dragging_p.y / size_rate;
            DrawEn.MoveViewerCenter(dragging_p);
            dragging_p.x = 0;
            dragging_p.y = 0;
        }
        break;
    }
    case WM_DESTROY:
        g_Quit = true;
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// “关于”框的消息处理程序。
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
