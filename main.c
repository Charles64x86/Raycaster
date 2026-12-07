#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#define APPNAME "Raycaster"

#define WIN_WIDTH 900
#define WIN_HEIGHT 600

#define FOV 

typedef struct {
    float x, y;
} vector2;


bool is_running = true;


const uint8_t tile_size = 50;
const uint8_t map[5][5] = {
    {0, 0, 1, 0, 0},
    {0, 0, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {1, 0, 0, 1, 0},
    {1, 1, 0, 0, 0},
};

typedef struct {
    float x, y;
    vector2 dir;
    vector2 cam_plane;
    vector2 grid;

} player_struct;
player_struct p;

void render_screen(SDL_Renderer *renderer);

int main(void)
{   
    SDL_InitSubSystem(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow(APPNAME, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_WIDTH, WIN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);

    p.grid.x = 2;
    p.grid.y = 4;
    p.x = (p.grid.x*tile_size) - 25;
    p.y = (p.grid.y*tile_size) - 25;
    p.dir = (vector2){1, 0};
    p.cam_plane = (vector2){0, 0.66};

    while(is_running) {
        SDL_Event event;

        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT) {
                is_running = false;
            }
        }

        //Clear Screen           
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);


        

        render_screen(renderer);

    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();


    return 0;
}

void render_screen(SDL_Renderer *renderer)
{

    for(int x = 0; x < WIN_WIDTH; x++) {
        float camera_x = 2*x / (float)(WIN_WIDTH) - 1;

        vector2 ray_dir = (vector2){p.dir.x + p.cam_plane.x * camera_x,
                                    p.dir.y + p.cam_plane.y * camera_x};


        vector2 delta_dist;
        if(ray_dir.x == 0) delta_dist.x = 1e30;
        else               delta_dist.x = (fabs(1/ray_dir.x));
        if(ray_dir.y == 0) delta_dist.y = 1e30;
        else               delta_dist.y = (fabs(1/ray_dir.y));
    
        int x_step, y_step;
        float side_dist_x;
        float side_dist_y;

        int map_x = (int)(p.grid.x);
        int map_y = (int)(p.grid.y);

        if(ray_dir.x < 0) {
            x_step = -1;
            side_dist_x = (p.grid.x - map_x) * delta_dist.x;
        }
        else {
            x_step = 1;
            side_dist_x = (map_x + 1.0 - p.grid.x) * delta_dist.x;
        }
        if(ray_dir.y < 0) {
            y_step = -1;
            side_dist_y = (p.grid.y - map_y) * delta_dist.y;
        }
        else {
            y_step = 1;
            side_dist_y = (map_y + 1.0 - p.grid.y) * delta_dist.y;
        }





        SDL_SetRenderDrawColor(renderer, 0, x, 0, 255);
        SDL_RenderDrawLine(renderer, p.x, p.y, p.x + ray_dir.x * 100, p.y + ray_dir.y * 100);
    }

    SDL_RenderPresent(renderer);
}
