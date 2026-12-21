#include "ConsoleMenu.h"

#include <cstdlib>
#include <exception>
#include <iostream>

#include <windows.h>

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    try {
        ConsoleMenu menu;
        menu.Run();
    } catch (const std::exception& iException) 
    {
        std::cerr << "Ошибка запуска программы: "
                  << iException.what()<< '\n';

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}