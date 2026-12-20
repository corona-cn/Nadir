#include <windows.h>

#include "../common/CommonLogger.hpp"

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    CommonLogger::setRoot(PROJECT_SOURCE_DIR);



    return 0;
}