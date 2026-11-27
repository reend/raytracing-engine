#include <SDL3/SDL_main.h>

#include <exception>
#include <iostream>

#include "app/Application.hpp"

int main()
{
    try
    {
        Application app;

        return app.run();
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';

        return 1;
    }
}