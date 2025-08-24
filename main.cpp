#include <iostream>
#include <Windows.h>
#include <TlHelp32.h>
#include <tchar.h>
#include <string>

void ClearScreen(COORD homeCoords)
{
    HANDLE                     hStdOut;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD                      count;
    DWORD                      cellCount;

    hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdOut == INVALID_HANDLE_VALUE) return;

    /* Get the number of cells in the current buffer */
    if (!GetConsoleScreenBufferInfo(hStdOut, &csbi)) return;
    cellCount = csbi.dwSize.X * csbi.dwSize.Y;

    /* Fill the entire buffer with spaces */
    if (!FillConsoleOutputCharacter(
        hStdOut,
        (TCHAR)' ',
        cellCount,
        homeCoords,
        &count
    )) return;

    /* Fill the entire buffer with the current colors and attributes */
    if (!FillConsoleOutputAttribute(
        hStdOut,
        csbi.wAttributes,
        cellCount,
        homeCoords,
        &count
    )) return;

    /* Move the cursor home */
    SetConsoleCursorPosition(hStdOut, homeCoords);
}

DWORD GetModuleBaseAddress(DWORD pID) {
    DWORD dwModuleBaseAddress = 0;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pID); // make snapshot of all modules within process
    MODULEENTRY32 ModuleEntry32 = { 0 };
    ModuleEntry32.dwSize = sizeof(MODULEENTRY32);

    if (Module32First(hSnapshot, &ModuleEntry32)) //store first Module in ModuleEntry32
    {
        do {
            if ((_tcscmp(ModuleEntry32.szModule, "Skullgirls.exe") == 0) or (_tcscmp(ModuleEntry32.szModule, "SkullGirls.exe") == 0)) // if Found Module matches Module we look for -> done!
            {
                dwModuleBaseAddress = (DWORD)ModuleEntry32.modBaseAddr;
                break;
            }
        } while (Module32Next(hSnapshot, &ModuleEntry32)); // go through Module entries in Snapshot and store in ModuleEntry32


    }
    CloseHandle(hSnapshot);
    return dwModuleBaseAddress;
}

int main() {
    bool change = false;
	while (true)
	{
		HWND hwnd = FindWindowA(NULL, "Skullgirls Encore");
		if (hwnd != NULL) {
            ClearScreen({ 0,0 });
            std::cout << "Find Window!" << '\n';
            DWORD ProcID;
            GetWindowThreadProcessId(hwnd, &ProcID);
            HANDLE processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, ProcID);
            if (ProcID == NULL) {
                std::cout << "Can't handle process!" << '\n';
                break;
            }
            else
            {
                    DWORD gameBaseAddress = GetModuleBaseAddress(ProcID);
                    std::cout << std::hex << gameBaseAddress << '\n';
                    char old[4];
                    char old2[3];
                    char new1[4] = { 0x39, 0x8E, 0x63, 0x3C };
                    char new2[3] = { 0x83,0xF8, 0x00 };
                    ReadProcessMemory(processHandle, (LPVOID)(gameBaseAddress + 0x3FCC90), &old, sizeof(old), 0);
                    ReadProcessMemory(processHandle, (LPVOID)(gameBaseAddress + 0x176CAB), &old2, sizeof(old2), 0);
                    DWORD oldprotect;
                    VirtualProtectEx
                    (
                        processHandle,
                        LPVOID(gameBaseAddress + 0x3FCC00),
                        0x4,
                        PAGE_EXECUTE_READWRITE,
                        &oldprotect
                    );

                    WriteProcessMemory(processHandle, (LPVOID)(gameBaseAddress + 0x3FCC90), &new1, sizeof new1, 0);
                    VirtualProtectEx
                    (
                        processHandle,
                        LPVOID(gameBaseAddress + 0x3FCC00),
                        0x4,
                        oldprotect,
                        0
                    );
                    WriteProcessMemory(processHandle, (LPVOID)(gameBaseAddress + 0x176CAB), &new2, sizeof new2, 0);
                    
                    std::cout << "Press ENTER to revert changes" << '\n';

                    std::cin.get();

                    VirtualProtectEx
                    (
                        processHandle,
                        LPVOID(gameBaseAddress + 0x3FCC00),
                        0x4,
                        PAGE_EXECUTE_READWRITE,
                        &oldprotect
                    );

                    WriteProcessMemory(processHandle, (LPVOID)(gameBaseAddress + 0x3FCC90), &old, sizeof old, 0);
                    VirtualProtectEx
                    (
                        processHandle,
                        LPVOID(gameBaseAddress + 0x3FCC00),
                        0x4,
                        oldprotect,
                        0
                    );
                    WriteProcessMemory(processHandle, (LPVOID)(gameBaseAddress + 0x176CAB), &old2, sizeof old2, 0);
                    std::cout << "Press ENTER to apply changes" << '\n';
                    std::cin.get();
                }
		}
		else {
            ClearScreen({ 0,0 });
			std::cout << "Can't find Window" << '\n';
			Sleep(1000);
		}
	}
}