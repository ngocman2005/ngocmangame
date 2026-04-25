#include "structures.h"

int main() {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif

    while (true) {
        cls();
        cout << CYAN << "===== MAZE PRO ULTIMATE =====\n" << RESET;
        cout << "1. Easy (8x8)\n2. Normal (12x12)\n3. Hard (16x16)\n4. Help\n0. Exit\nChoose: ";
        int c; cin >> c;
        if (c == 0) break;
        if (c == 1) play(8);
        else if (c == 2) play(12);
        else if (c == 3) play(16);
        else if (c == 4) help();
    }
    return 0;
}