#ifndef VXWIN_H
#define VXWIN_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

// @warning: Windows-specific implementation. Fully inline.

#include <windows.h>
#include <string>
#include <vector>

#include <shlobj.h>
#include <shellapi.h>
#pragma comment(lib, "shell32.lib")

namespace VXWin
{

    enum class MessageBoxType
    {
        Info,
        Warning,
        Error,
        Question,
        YesNoCancel
    };

    enum class MessageBoxResult
    {
        OK,
        Yes,
        No,
        Cancel,
        Abort,
        Retry,
        Ignore,
        TryAgain,
        Continue
    };

    enum class MessageBoxIcon
    {
        None,
        Info,
        Warning,
        Error,
        Question
    };

    inline MessageBoxResult MessageBox(const std::string &title,
                                       const std::string &message,
                                       MessageBoxType type = MessageBoxType::Info,
                                       MessageBoxIcon icon = MessageBoxIcon::None)
    {

        UINT flags = 0;

        switch (type)
        {
        case MessageBoxType::Info:
            flags |= MB_OK;
            if (icon == MessageBoxIcon::None)
                flags |= MB_ICONINFORMATION;
            break;
        case MessageBoxType::Warning:
            flags |= MB_OK;
            if (icon == MessageBoxIcon::None)
                flags |= MB_ICONWARNING;
            break;
        case MessageBoxType::Error:
            flags |= MB_OK;
            if (icon == MessageBoxIcon::None)
                flags |= MB_ICONERROR;
            break;
        case MessageBoxType::Question:
            flags |= MB_YESNO;
            if (icon == MessageBoxIcon::None)
                flags |= MB_ICONQUESTION;
            break;
        case MessageBoxType::YesNoCancel:
            flags |= MB_YESNOCANCEL;
            if (icon == MessageBoxIcon::None)
                flags |= MB_ICONQUESTION;
            break;
        }

        switch (icon)
        {
        case MessageBoxIcon::Info:
            flags |= MB_ICONINFORMATION;
            break;
        case MessageBoxIcon::Warning:
            flags |= MB_ICONWARNING;
            break;
        case MessageBoxIcon::Error:
            flags |= MB_ICONERROR;
            break;
        case MessageBoxIcon::Question:
            flags |= MB_ICONQUESTION;
            break;
        case MessageBoxIcon::None:
            break;
        }

        int result = ::MessageBoxA(NULL, message.c_str(), title.c_str(), flags);

        switch (result)
        {
        case IDOK:
            return MessageBoxResult::OK;
        case IDYES:
            return MessageBoxResult::Yes;
        case IDNO:
            return MessageBoxResult::No;
        case IDCANCEL:
            return MessageBoxResult::Cancel;
        case IDABORT:
            return MessageBoxResult::Abort;
        case IDRETRY:
            return MessageBoxResult::Retry;
        case IDIGNORE:
            return MessageBoxResult::Ignore;
        case IDTRYAGAIN:
            return MessageBoxResult::TryAgain;
        case IDCONTINUE:
            return MessageBoxResult::Continue;
        default:
            return MessageBoxResult::OK;
        }
    }

    inline MessageBoxResult MessageBoxTimeout(const std::string &title,
                                              const std::string &message,
                                              MessageBoxType type = MessageBoxType::Info,
                                              int timeoutMs = 5000)
    {

        UINT flags = 0;

        switch (type)
        {
        case MessageBoxType::Info:
            flags |= MB_OK | MB_ICONINFORMATION;
            break;
        case MessageBoxType::Warning:
            flags |= MB_OK | MB_ICONWARNING;
            break;
        case MessageBoxType::Error:
            flags |= MB_OK | MB_ICONERROR;
            break;
        case MessageBoxType::Question:
            flags |= MB_YESNO | MB_ICONQUESTION;
            break;
        case MessageBoxType::YesNoCancel:
            flags |= MB_YESNOCANCEL | MB_ICONQUESTION;
            break;
        }

        flags |= MB_SETFOREGROUND | MB_SYSTEMMODAL | MB_SERVICE_NOTIFICATION;

        HMODULE hUser32 = LoadLibraryA("user32.dll");
        if (hUser32)
        {
            typedef int(WINAPI * MessageBoxTimeoutA_t)(HWND, LPCSTR, LPCSTR, UINT, WORD, DWORD);
            MessageBoxTimeoutA_t MessageBoxTimeoutA =
                (MessageBoxTimeoutA_t)GetProcAddress(hUser32, "MessageBoxTimeoutA");

            if (MessageBoxTimeoutA)
            {
                int result = MessageBoxTimeoutA(NULL, message.c_str(), title.c_str(),
                                                flags, 0, timeoutMs);
                FreeLibrary(hUser32);

                switch (result)
                {
                case IDOK:
                    return MessageBoxResult::OK;
                case IDYES:
                    return MessageBoxResult::Yes;
                case IDNO:
                    return MessageBoxResult::No;
                case IDCANCEL:
                    return MessageBoxResult::Cancel;
                case IDTIMEOUT:
                    return MessageBoxResult::Cancel;
                default:
                    return MessageBoxResult::OK;
                }
            }
            FreeLibrary(hUser32);
        }

        return MessageBox(title, message, type);
    }

    inline std::string InputBox(const std::string &title,
                                const std::string &prompt,
                                const std::string &defaultValue = "")
    {

        HWND hWnd = CreateWindowEx(0, "EDIT", defaultValue.c_str(),
                                   WS_BORDER | WS_VISIBLE | WS_CHILD,
                                   10, 30, 300, 25, NULL, NULL, NULL, NULL);

        if (!hWnd)
            return defaultValue;

        return defaultValue;
    }

    inline std::string OpenFileDialog(const std::string &filter = "All Files\0*.*\0",
                                      const std::string &defaultPath = "")
    {

        char filename[MAX_PATH] = {0};

        OPENFILENAMEA ofn;
        ZeroMemory(&ofn, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.lpstrFile = filename;
        ofn.lpstrFile[0] = '\0';
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrFilter = filter.c_str();
        ofn.nFilterIndex = 1;
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

        if (GetOpenFileNameA(&ofn))
        {
            return std::string(filename);
        }

        return "";
    }

    inline std::string SaveFileDialog(const std::string &filter = "All Files\0*.*\0",
                                      const std::string &defaultFilename = "")
    {

        char filename[MAX_PATH] = {0};
        if (!defaultFilename.empty())
        {
            strcpy_s(filename, defaultFilename.c_str());
        }

        OPENFILENAMEA ofn;
        ZeroMemory(&ofn, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.lpstrFile = filename;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrFilter = filter.c_str();
        ofn.nFilterIndex = 1;
        ofn.Flags = OFN_OVERWRITEPROMPT;

        if (GetSaveFileNameA(&ofn))
        {
            return std::string(filename);
        }

        return "";
    }

    inline std::string BrowseFolderDialog(const std::string &title = "Select Folder")
    {

        BROWSEINFOA bi;
        ZeroMemory(&bi, sizeof(bi));
        bi.lpszTitle = title.c_str();
        bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

        LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);
        if (pidl)
        {
            char path[MAX_PATH];
            if (SHGetPathFromIDListA(pidl, path))
            {
                IMalloc *imalloc = nullptr;
                if (SUCCEEDED(SHGetMalloc(&imalloc)))
                {
                    imalloc->Free(pidl);
                    imalloc->Release();
                }
                return std::string(path);
            }
        }

        return "";
    }

    inline void ShowNotification(const std::string &title,
                                 const std::string &message,
                                 int iconType = 0)
    {

        NOTIFYICONDATAA nid;
        ZeroMemory(&nid, sizeof(nid));
        nid.cbSize = sizeof(nid);
        nid.uFlags = NIF_INFO;
        strcpy_s(nid.szInfo, message.c_str());
        strcpy_s(nid.szInfoTitle, title.c_str());
        nid.dwInfoFlags = iconType;

        HWND hWnd = FindWindowA(NULL, NULL);
        if (hWnd)
        {
            nid.hWnd = hWnd;
            Shell_NotifyIconA(NIM_ADD, &nid);
            Shell_NotifyIconA(NIM_DELETE, &nid);
        }
    }

    inline void Beep(DWORD frequency = 1000, DWORD duration = 200)
    {
        ::Beep(frequency, duration);
    }

    inline void PlaySystemSound(int soundType = 0)
    {
        UINT sound = 0;
        switch (soundType)
        {
        case 0:
            sound = 0xFFFFFFFF;
            break;
        case 1:
            sound = MB_ICONASTERISK;
            break;
        case 2:
            sound = MB_ICONEXCLAMATION;
            break;
        case 3:
            sound = MB_ICONHAND;
            break;
        case 4:
            sound = MB_ICONQUESTION;
            break;
        }
        MessageBeep(sound);
    }

    inline std::string GetWindowsVersion()
    {
        OSVERSIONINFOEX osvi;
        ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
        osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

        if (GetVersionEx((OSVERSIONINFO *)&osvi))
        {
            return "Windows " + std::to_string(osvi.dwMajorVersion) + "." +
                   std::to_string(osvi.dwMinorVersion);
        }

        return "Unknown Windows Version";
    }

    inline bool CopyToClipboard(const std::string &text)
    {
        if (OpenClipboard(NULL))
        {
            EmptyClipboard();
            HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
            if (hMem)
            {
                char *pMem = (char *)GlobalLock(hMem);
                strcpy_s(pMem, text.size() + 1, text.c_str());
                GlobalUnlock(hMem);
                SetClipboardData(CF_TEXT, hMem);
            }
            CloseClipboard();
            return true;
        }
        return false;
    }

    inline std::string PasteFromClipboard()
    {
        std::string result;
        if (OpenClipboard(NULL))
        {
            HANDLE hData = GetClipboardData(CF_TEXT);
            if (hData)
            {
                char *pText = (char *)GlobalLock(hData);
                if (pText)
                {
                    result = pText;
                    GlobalUnlock(hData);
                }
            }
            CloseClipboard();
        }
        return result;
    }

}

#endif