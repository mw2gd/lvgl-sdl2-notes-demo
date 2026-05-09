#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include "macros.hpp"
#include "app.hpp"

//=========================================================
// Function: main
// Summary:  Entry point of the program
//=========================================================
int main(int argc, char* argv[])
{
    App app;
    
    if (!app.Startup())
    {
        app.Cleanup();
        return EXIT_FAILURE;
    }

    app.Loop();
    app.Cleanup();

    return EXIT_SUCCESS;
}
