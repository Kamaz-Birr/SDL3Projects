#define SDL_MAIN_USE_CALLBACKS

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;
static SDL_Texture* texture = NULL;

int window_width = 800;
int window_height = 600;
uint32_t* pixel_buffer = NULL;

static void setup(void) {
	// Any setup code can go here
	// Allocate the required memory for the pixel buffer
	pixel_buffer = (uint32_t*)SDL_malloc(window_width * window_height * sizeof(uint32_t));

	// Create the texture that we will use to render the pixel buffer to the screen
	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, window_width, window_height);
}

void render_pixel_buffer(void) {
	if (pixel_buffer != NULL && texture != NULL) {
		// Update the texture with the pixel buffer data
		SDL_UpdateTexture(texture, NULL, pixel_buffer, window_width * sizeof(uint32_t));
		// Copy the texture to the renderer
		SDL_RenderTexture(renderer, texture, NULL, NULL);
	}
}

void clear_pixel_buffer(uint32_t color) {
	if (pixel_buffer != NULL) {
		int total_pixels = window_width * window_height;
		for (int i = 0; i < total_pixels; i++) {
			pixel_buffer[i] = color;
		}
	}
}

void draw_grid(uint32_t color, int spacing) {
	if (pixel_buffer != NULL) {
		// Draw vertical lines
		for (int x = 0; x < window_width; x += spacing) {
			for (int y = 0; y < window_height; y++) {
				pixel_buffer[y * window_width + x] = color;
			}
		}
		// Draw horizontal lines
		for (int y = 0; y < window_height; y += spacing) {
			for (int x = 0; x < window_width; x++) {
				pixel_buffer[y * window_width + x] = color;
			}
		}
	}
}

void draw_rectangle(int x, int y, int width, int height, uint32_t color) {
	if (pixel_buffer != NULL) {
		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				int current_y = y + i;
				int current_x = x + j;
				pixel_buffer[current_y * window_width + current_x] = color;
			}
		}
	}
}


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
	draw_rectangle(100, 100, 400, 150, 0xFFFF0000); // ARGB format
	draw_grid(0xFF000000, 10); // ARGB format
	render_pixel_buffer();
	clear_pixel_buffer(0xFFEEEEEE); // ARGB format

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