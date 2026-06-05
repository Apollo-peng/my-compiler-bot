#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

int main() {
    char exePath[MAX_PATH];
    char iniPath[MAX_PATH];
    
    GetFullPathNameA("config.ini", MAX_PATH, iniPath, NULL);

    GetPrivateProfileStringA(
        "AppConfig", 
        "TargetKey", 
        "NOT_FOUND", 
        exePath, 
        MAX_PATH, 
        iniPath
    );

    if (strcmp(exePath, "NOT_FOUND") == 0) {
        printf("Error: Cannot find [AppConfig] -> TargetKey in config.ini\n");
        return 1;
    }

    printf("Target Path: %s\n", exePath);

    HINSTANCE result = ShellExecuteA(NULL, "open", exePath, NULL, NULL, SW_SHOWNORMAL);
    
    if ((int)result <= 32) {
        printf("Execute failed! Error code: %d\n", (int)result);
        return 1;
    }

    printf("Program started successfully!\n");
    return 0;
}
