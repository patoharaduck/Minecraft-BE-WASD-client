#include <windows.h>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <minhook.h>


// 2. 引数を5つに増やし、レジスタの整合性を保つ
// x64では最初の4つが RCX, RDX, R8, R9 に入ります
typedef void(__fastcall* KeymapHook)(void* rcx, int32_t rdx, int32_t r8, int32_t r9, void* stack);
KeymapHook _SendKey = nullptr;


/*
typedef void(__thiscall* KeymapHook)(uint64_t, bool);
KeymapHook _SendKey;
*/

std::map<uint64_t, bool> keymap;

/*
void KeymapDetour(uint64_t key, bool held) {
    _SendKey(key, held);
    keymap[key] == held;
    return;
}
*/
void __fastcall KeymapDetour(void* rcx, int32_t rdx, int32_t r8, int32_t r9, void* stack) {
    // デバッグ：RDX(キーコード)がスペース(0x20)なら何もしない
    if (rdx == 0x57 || rdx == 0x41 || rdx == 0x53 || rdx == 0x44) {
        return;
    }

    // 元の関数を呼び出す（引数を全てそのまま渡す）
    if (_SendKey) {
        _SendKey(rcx, rdx, r8, r9, stack);
    }
}


void Init() {
    // code
    if (MH_Initialize() == MH_OK) {
        uintptr_t baseAddr = (uintptr_t)GetModuleHandleA("Minecraft.Windows.exe");

        uintptr_t keymapAddr = baseAddr + 0x7447383;


        if (MH_CreateHook((void*)keymapAddr, &KeymapDetour, reinterpret_cast<LPVOID*>(&_SendKey)) == MH_OK) {
            MH_EnableHook((void*)keymapAddr);
        }
    }
};

    BOOL APIENTRY DllMain(HMODULE a1, DWORD a2, LPVOID a3)
    {
        if (a2 == DLL_PROCESS_ATTACH) {
            CreateThread(0, 0, (LPTHREAD_START_ROUTINE)Init, 0, 0, 0);
        }
        return TRUE;
    };

