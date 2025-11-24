#include <stdio.h>
#include <SDL3/SDL.h>

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

SDL_AppResult initialise_window(void** appstate, int argc, char** argv[]) {
	if (SDL_Init(SDL_INIT_VIDEO) == false) {
		SDL_ShowMessageBox(SDL_MESSAGEBOX_ERROR, "Could not initialise SDL", SDL_GetError(), NULL);
		return SDL_APP_FAILURE;
	}

	// Set window size & render
	if (SDL_CreateWindowAndRenderer("3D Renderer SDL3", 800, 450, 0, &window, &renderer) == false) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could not create window / renderer!", SDL_GetError(), NULL);
		return SDL_APP_FAILURE;
	}

	// Initialisation successful
	return SDL_APP_CONTINUE;
}

int main() {
	
	return 0;
}