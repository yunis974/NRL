#include <SDL3/SDL.h>
#include "type.h"
#include "window.hpp"
#include "text.hpp"
#include <string>
//minimal example: an empty window, closed with the window button

int main(){

   if (!SDL_Init(SDL_INIT_VIDEO))
   {
    SDL_Log("SDL_Init Error: %s",SDL_GetError());
    return 1;
   }

   if (!TTF_Init())
   {
    SDL_Log("TTF_Init Error: %s",SDL_GetError());
    SDL_Quit();
    return 1;
   }


//the window is in its own scope so it is destroyed before SDL_Quit()
    Window window("NRL", Transform{ .scale{800, 480} });
   Text txt(window.GetRenderer(), "Hello World", "/home/yunis/NRL/assets/fonts/DejaVuSans.ttf", 20,Transform{.position{100, 100}, .scale{10,10}}, Style{.color{255,0,0}, .visible{true}});
   Text debug(window.GetRenderer(), "yo", "/home/yunis/NRL/assets/fonts/DejaVuSans.ttf", 20, Transform{.position{10, 10}, .scale{10,10}}, Style{.color{255,0,0}, .visible{true}});

    bool running = true;
    while(running)
    {
        SDL_Event event;
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }

        window.Render();
        txt.transform.position.x += 1;
        debug.SetText(std::to_string(txt.transform.position.x));
        txt.Render();
        debug.Render();
        SDL_RenderPresent(window.GetRenderer());
        SDL_Delay((float)(1/60));
    }

   SDL_Quit();
   return 0;
}
