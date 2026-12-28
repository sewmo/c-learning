#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

void sendMouseLeftClick() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_MOUSE;
    inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

    inputs[1].type = INPUT_MOUSE;
    inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

    SendInput(2, inputs, sizeof(INPUT));
}

void sendMouseRightClick() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_MOUSE;
    inputs[0].mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;

    inputs[1].type = INPUT_MOUSE;
    inputs[1].mi.dwFlags = MOUSEEVENTF_RIGHTUP;

    SendInput(2, inputs, sizeof(INPUT));
}

int main() {
    int delay, type, duration;
    printf("Enter in a delay between clicks (ms): ");
    scanf("%d", &delay);
    printf("Enter in a duration (ms): ");
    scanf("%d", &duration);
    printf("Left Click (1) Right Click (2): ");
    scanf("%d", &type);

    system("cls");

    printf("Chosen delay = %dms\n", delay);
    printf("Chosen duration = %dms\n", duration);
    printf("Chosen type = %d\n", type);

    printf("Auto clicker will start in 5 seconds:\n");
    for (int i = 4; i > 0; i--) {
        printf("%d seconds...\n", i);
        Sleep(1000);
    }

    printf("Starting auto clicker...\n");

    ULONGLONG startTime = GetTickCount64();

    ULONGLONG endTime = startTime + duration;

    while (GetTickCount64() < endTime) {
        if (type == 1) sendMouseLeftClick();
        else sendMouseRightClick();
        Sleep(delay);
        printf("%llu ms\n", endTime - GetTickCount64());
    }

    system("cls");

    printf("Auto clicker has finished auto clicking!\n");
    
    return EXIT_SUCCESS;
}