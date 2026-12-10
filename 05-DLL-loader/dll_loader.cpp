#include <windows.h>
#include <iostream>

typedef int (WINAPI *MessageBoxFunction)(HWND,LPCSTR,LPCSTR,UINT);

int main()
{
    HMODULE library = LoadLibraryA("user32.dll");
    if(library == nullptr)
    {
        std::cout << "[-] LoadLibraryA failed: " << GetLastError() << std::endl;
        return 1;
    }
    std::cout << "[+] user32.dll loaded" << std::endl;

    FARPROC address = GetProcAddress(library, "MessageBoxA");
    if(address == nullptr)
    {
        std::cout << "[-] GetProcAddress failed: " << GetLastError() << std::endl;
        FreeLibrary(library);
        return 1;
    }
    std::cout << "[+] MessageBoxA is found" << std::endl;

    MessageBoxFunction messageBox = reinterpret_cast<MessageBoxFunction>(address);

    messageBox(nullptr,"Hello from DLL!", "DLL Test", MB_OK);

    FreeLibrary(library);

    return 0;
}