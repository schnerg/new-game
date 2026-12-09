#include "include/main.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <stdbool.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

typedef void u0;


typedef struct
{
	i32 window_width, window_height;
	SDL_Window * window;
	SDL_Renderer * renderer;
	bool done;
}GameState;


u0 init( GameState * state )
{
	state->window_width = 640;
	state->window_height = 360;

	state->window = SDL_CreateWindow( "Overworld", state->window_width, state->window_height, SDL_WINDOW_MAXIMIZED | SDL_WINDOW_RESIZABLE );
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	state->done = false;
	return;
}


u0 update( GameState *state )
{
	SDL_Event e;
	while( SDL_PollEvent( &e ) )
	{
		switch ( e.type ) 
		{
			case SDL_EVENT_QUIT:
			{
				state->done = true;
			}break;
		}
	}
	return;
}


u0 render( GameState * state )
{
	SDL_SetRenderDrawColor( state->renderer, 50, 50, 200, 255 );
	SDL_RenderClear( state->renderer );
	SDL_RenderPresent( state->renderer );
	return;
}


u0 quit( GameState * state )
{
	SDL_DestroyWindow( state->window );
	SDL_DestroyRenderer( state->renderer );
	return;
}


int main()
{
	GameState state;
	init( &state );
	while( !state.done )
	{
		update( &state );
		render( &state );
	}
	quit( &state );
	return 0;
}
