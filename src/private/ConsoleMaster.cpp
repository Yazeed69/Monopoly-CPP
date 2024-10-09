#include "ConsoleMaster.h"
#include <cstdlib>
#include <chrono>
#include <thread>

#ifdef _WIN32
    void wait(int ms) {
        Sleep(ms);  // Sleep is in milliseconds so multiply seconds by 1000
    }
#else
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
