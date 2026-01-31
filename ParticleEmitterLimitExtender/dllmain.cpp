#include <windows.h>

void WriteToMemory(DWORD_PTR address, const char* bytes, size_t size)
{

    DWORD_PTR baseAddress = (DWORD_PTR)GetModuleHandle(NULL);
    if (baseAddress == 0) return;

    DWORD_PTR patchAddress = baseAddress + address;

    DWORD oldProtect;
    if (!VirtualProtect((LPVOID)patchAddress, size, PAGE_EXECUTE_READWRITE, &oldProtect))
    {
        return;
    }

    memcpy((LPVOID)patchAddress, bytes, size);

    VirtualProtect((LPVOID)patchAddress, size, oldProtect, &oldProtect);
}


BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {

        const char patch1_bytes[] = { (char)0x00, (char)0x01 };
        WriteToMemory(0x6EBAB2, patch1_bytes, sizeof(patch1_bytes));

        const char patch2_bytes[] = { (char)0x80 };
        WriteToMemory(0x6EBAD1, patch2_bytes, sizeof(patch2_bytes));
    }

    return TRUE;
}