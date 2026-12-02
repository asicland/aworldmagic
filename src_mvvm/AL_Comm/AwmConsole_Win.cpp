#include <AL_Comm/BuildOptions.h>
#include <Windows.h>

#include <AL_Comm/AwmConsole.h>
#include "AwmConsole_Win.hpp"

#include <windows.h>
#include <cstdio>

static BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType)
{
    if (ctrlType == CTRL_CLOSE_EVENT) {
        //FreeConsole();
        return TRUE;
    }
    return FALSE;
}

static void DisableConsoleCloseButton()
{
#ifdef Q_OS_WIN
    HWND hwnd = GetConsoleWindow();
    if (!hwnd) return;
    HMENU hMenu = GetSystemMenu(hwnd, FALSE);
    if (!hMenu) return;
    DeleteMenu(hMenu, SC_CLOSE, MF_BYCOMMAND);
    DrawMenuBar(hwnd); // UI ???
#endif
}

static void BringConsoleToTop()
{
#ifdef Q_OS_WIN
    HWND hwnd = GetConsoleWindow();
    if (!hwnd) return;
    
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE); // ??????? ?????? ????
    }

    // ??? ??(top-most)?? ??? ?????? ??? ?? ???? ????
    //SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(hwnd);    // ?????? ???
    SetActiveWindow(hwnd);
#endif
}

void AwmConsole_Win::Show()
{
    if (AllocConsole()) {
        //SetConsoleCtrlHandler(ConsoleCtrlHandler, TRUE);
        DisableConsoleCloseButton();
    }
    else {
        BringConsoleToTop();
    }

    NotifyVisibilityChanged(true);
}

void AwmConsole_Win::Hide()
{
    FreeConsole();
    NotifyVisibilityChanged(false);
}

void AwmConsole_Win::Print(const QString& msg)
{
    const HANDLE h = CreateFileW(L"CONOUT$", GENERIC_WRITE, FILE_SHARE_WRITE,
        nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return;
    const std::wstring w = msg.toStdWString();
    DWORD written = 0;
    WriteConsoleW(h, w.data(), static_cast<DWORD>(w.size()), &written, nullptr);
    CloseHandle(h);
}

void AwmConsole_Win::ClearScreen()
{
    const HANDLE h = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return;

    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(h, &info)) {
        CloseHandle(h);
        return;
    }

    const DWORD cellCount = static_cast<DWORD>(info.dwSize.X) * static_cast<DWORD>(info.dwSize.Y);
    const COORD home = { 0, 0 };
    DWORD written = 0;
    if (!FillConsoleOutputCharacterW(h, L' ', cellCount, home, &written)) {
        CloseHandle(h);
        return;
    }
    if (!FillConsoleOutputAttribute(h, info.wAttributes, cellCount, home, &written)) {
        CloseHandle(h);
        return;
    }
    SetConsoleCursorPosition(h, home);

    // Keep the same window size but anchor the viewport at buffer (0,0), so
    // subsequent WriteConsole output at the cursor is visible immediately.
    const SHORT bufW = info.dwSize.X;
    const SHORT bufH = info.dwSize.Y;
    if (bufW > 0 && bufH > 0) {
        SHORT winW = static_cast<SHORT>(info.srWindow.Right - info.srWindow.Left + 1);
        SHORT winH = static_cast<SHORT>(info.srWindow.Bottom - info.srWindow.Top + 1);
        if (winW < 1)
            winW = 1;
        if (winH < 1)
            winH = 1;
        if (winW > bufW)
            winW = bufW;
        if (winH > bufH)
            winH = bufH;

        SMALL_RECT newWin;
        newWin.Left = 0;
        newWin.Top = 0;
        newWin.Right = static_cast<SHORT>(newWin.Left + winW - 1);
        newWin.Bottom = static_cast<SHORT>(newWin.Top + winH - 1);
        if (newWin.Right >= bufW)
            newWin.Right = static_cast<SHORT>(bufW - 1);
        if (newWin.Bottom >= bufH)
            newWin.Bottom = static_cast<SHORT>(bufH - 1);
        SetConsoleWindowInfo(h, TRUE, &newWin);
    }

    CloseHandle(h);
}
