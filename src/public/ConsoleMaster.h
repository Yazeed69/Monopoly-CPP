#ifndef CONSOLEMASTER_H
#define CONSOLEMASTER_H

#include <cstdlib>
#include <chrono>
#include <thread>


#ifdef _WIN32
    #include <windows.h>  // Include for Windows
    void wait(int ms) {
        Sleep(ms);  // Sleep is in milliseconds so multiply seconds by 1000
    }
#else
    #include <unistd.h>  // Include for Unix/Linux systems
    void wait(int seconds) {
        sleep(seconds);  // sleep is in seconds
    }
#endif


void clear_console() {
    #ifdef _WIN32
        std::system("CLS");
    #else
        std::system("clear");
    #endif
}


#endif // CONSOLEMASTER_h


