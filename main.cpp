#define NOGDI
#define WIN32_LEAN_AND_MEAN

#include "include/process_scanner.h"
#include "include/inject_dll.h"

#include "include/raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "include/raygui.h"

#define MAX_GUI_STYLES_AVAILABLE 20
#include "include/styles/style_advance.h"
#include "include/styles/style_amber.h"
#include "include/styles/style_ashes.h"
#include "include/styles/style_bluish.h"
#include "include/styles/style_brick.h"
#include "include/styles/style_candy.h"
#include "include/styles/style_cherry.h"
#include "include/styles/style_cyber.h"
#include "include/styles/style_dark.h"
#include "include/styles/style_enefete.h"
#include "include/styles/style_genesis.h"
#include "include/styles/style_jungle.h"
#include "include/styles/style_lavanda.h"
#include "include/styles/style_pocket.h"
#include "include/styles/style_rltech.h"
#include "include/styles/style_sunny.h"
#include "include/styles/style_terminal.h"
#include "include/styles/style_turbo.h"
#include "include/styles/style_wisteria.h"


#include <string>
#include <iostream>
#include <format>

const int WINDOW_HEIGHT = 720;
const int WINDOW_WIDTH = 1280;
const int WINDOW_TARGET_FPS = 60;
const int WINDOW_TEXT_SIZE = 24;
const char* WINDOW_TITLE = "Process Scanner v0.2b";

int VisualStyleActive = 0;
int PrevVisualStyleActive = -1;

int ChangeStyle();

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(WINDOW_TARGET_FPS);
    SetExitKey(KEY_ESCAPE);
    GuiSetStyle(DEFAULT, TEXT_SIZE, WINDOW_TEXT_SIZE);

    int ScrollIndex = 0;
    int Active = -1;
    int Focus = -1;

    uint32_t SelectedPID = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);

        std::vector<Process> ProcessList = GetProcesses();

        if (SelectedPID != 0) {
            Active = -1; //Temporarily deselect

            for (int i = 0; i < ProcessList.size(); i++) { //Loop through everything
                if (ProcessList[i].ProcessID == SelectedPID) {
                    Active = i;
                    break;
                }
            }
        }

        std::vector<char*> GuiList;

        for (Process& process : ProcessList) {
            GuiList.push_back(process.ProcessName.data());
        }

        if (Active >= 0) { //Process is selected
            std::string ProcessMemory = std::format("{:.1f}MiB", GetProcessMemory(ProcessList[Active]));
            GuiPanel((Rectangle) { 0, 0, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT }, "Explorer");
            GuiPanel((Rectangle) { WINDOW_WIDTH / 2.0f, 0, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT }, "Properties");
            GuiListViewEx((Rectangle) { 0, 0, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT }, GuiList.data(), (int)GuiList.size(), &ScrollIndex, &Active, &Focus);
            if (Active >= 0 && Active <= ProcessList.size()) {
                SelectedPID = ProcessList[Active].ProcessID;
            }
            if (GuiButton((Rectangle) { WINDOW_WIDTH / 1.6f, WINDOW_HEIGHT / 2.4f, WINDOW_WIDTH / 4.0f, WINDOW_HEIGHT / 8.0f }, "Terminate Process")) {
                KillProcess(ProcessList[Active]);
            }
            if (GuiButton((Rectangle) { WINDOW_WIDTH / 1.6f, WINDOW_HEIGHT / 3.5f, WINDOW_WIDTH / 4.0f, WINDOW_HEIGHT / 8.0f }, "Inject DLL")) {
                InjectDLL(ProcessList[Active].ProcessID);
            }
            if (GuiButton((Rectangle){WINDOW_WIDTH / 1.6, WINDOW_HEIGHT / 1.4, WINDOW_WIDTH / 4.0f, WINDOW_HEIGHT / 8.0f}, "Change Theme")) {
                VisualStyleActive++;

                if (VisualStyleActive >= MAX_GUI_STYLES_AVAILABLE) {
                    VisualStyleActive = 0;
                }

                ChangeStyle();
            }

            int OldTextSize = GuiGetStyle(DEFAULT, TEXT_SIZE);
            GuiSetStyle(DEFAULT, TEXT_SIZE, 32);
            GuiLabel((Rectangle){WINDOW_WIDTH / 1.6f, WINDOW_HEIGHT / 5.0f, WINDOW_WIDTH / 4.0f, WINDOW_HEIGHT / 8.0f,}, ProcessMemory.c_str());
            GuiSetStyle(DEFAULT, TEXT_SIZE, OldTextSize);
        }
        else { //Nothing Selected
            GuiPanel((Rectangle){0, 0, WINDOW_WIDTH, WINDOW_HEIGHT}, "Process List");
            GuiListViewEx((Rectangle){0, 0, WINDOW_WIDTH, WINDOW_HEIGHT}, GuiList.data(), (int)GuiList.size(), &ScrollIndex, &Active, &Focus);
            if (Active >= 0 && Active <= ProcessList.size()) {
                SelectedPID = ProcessList[Active].ProcessID;
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

int ChangeStyle() {
    if (VisualStyleActive != PrevVisualStyleActive) {

        GuiLoadStyleDefault();

        switch (VisualStyleActive) {
        case 0:  GuiLoadStyleDefault(); break;
        case 1:  GuiLoadStyleDark(); break;
        case 2:  GuiLoadStyleAdvance(); break;
        case 3:  GuiLoadStyleAmber(); break;
        case 4:  GuiLoadStyleAshes(); break;
        case 5:  GuiLoadStyleBluish(); break;
        case 6:  GuiLoadStyleBrick(); break;
        case 7:  GuiLoadStyleCandy(); break;
        case 8:  GuiLoadStyleCherry(); break;
        case 9:  GuiLoadStyleCyber(); break;
        case 10: GuiLoadStyleEnefete(); break;
        case 11: GuiLoadStyleGenesis(); break;
        case 12: GuiLoadStyleJungle(); break;
        case 13: GuiLoadStyleLavanda(); break;
        case 14: GuiLoadStylePocket(); break;
        case 15: GuiLoadStyleRLTech(); break;
        case 16: GuiLoadStyleSunny(); break;
        case 17: GuiLoadStyleTerminal(); break;
        case 18: GuiLoadStyleTurbo(); break;
        case 19: GuiLoadStyleWisteria(); break;
        default: break;
        }

        PrevVisualStyleActive = VisualStyleActive;
    }

    return 0;
}
