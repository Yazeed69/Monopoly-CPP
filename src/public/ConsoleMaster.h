#ifndef CONSOLEMASTER_H
#define CONSOLEMASTER_H

#include <cstdlib>

#ifdef _WIN32
    #include <windows.h>  // Include for Windows
    extern void wait(int ms);
#else
    #include <unistd.h>  // Include for Unix/Linux systems
    extern void wait(int seconds);
#endif

extern void clear_console();

#endif // CONSOLEMASTER_H
