#define SDL_MAIN_USE_CALLBACKS

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "display.h"
#include "vector.h"


// Initialise SDL3
SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv[]) {
	if (SDL_Init(SDL_INIT_VIDEO) == false) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could not initialise SDL", SDL_GetError(), NULL);
		return SDL_APP_FAILURE;
	}

	// Full screen dimensions can be obtained like this:
	const SDL_DisplayMode* display_mode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
	window_width = display_mode->w;
	window_height = display_mode->h;

	// Set window size & render
	if (SDL_CreateWindowAndRenderer("3D Renderer SDL3", window_width, window_height, 0, &window, &renderer) == false) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could not create window / renderer!", SDL_GetError(), NULL);
		return SDL_APP_FAILURE;
	}

	setup();

	// Initialisation successful
	return SDL_APP_CONTINUE;
}


// This function runs once per frame and is the heart of the program
SDL_AppResult SDL_AppIterate(void* appstate) {
	// Run here
	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
	SDL_RenderClear(renderer);

	// Drawing code can go here
	for (int i = 0; i < NUM_CUBE_POINTS; i++) {
		Vector2D point2D = project_ortho(cube_points[i]);
		draw_rectangle((int)point2D.x + (window_width/2), (int)point2D.y + (window_height/2), 4, 4, 0xFFFF00); // ARGB format
	}

	draw_pixel(20, 20, 0xFFFF0000); // ARGB format
	// draw_rectangle(800, 800, 400, 150, 0xFFFF00FF); // ARGB format
	// draw_grid(0xFF000000, 10); // ARGB format
	draw_bg_points(0xFFCCCCCC); // ARGB format
	render_pixel_buffer();
	clear_pixel_buffer(0xFF000000); // ARGB format

	SDL_RenderPresent(renderer);

	return SDL_APP_CONTINUE;
}


// This function runs when a new event occurs
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	switch (event->type) {
	case SDL_EVENT_QUIT:
		// end the program, reporting success to the OS
		return SDL_APP_SUCCESS;
	case SDL_EVENT_KEY_DOWN:
		if (event->key.key == SDLK_ESCAPE) {
			// end the program on the ESC key, returning success to the OS
			return SDL_APP_SUCCESS;
		}
	default:
		break;
	}

	return SDL_APP_CONTINUE;
}


// This function runs once at shutdown
void SDL_AppQuit(void* appstate, SDL_AppResult result) {
	// Any shutdown code can go here
	SDL_free(pixel_buffer);
	pixel_buffer = NULL;
	// SDL will clean up the window/renderer for us.
}