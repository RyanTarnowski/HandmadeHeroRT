//This is an include guard to ensure we can't include this h file twice
#if !defined(HANDMADE_H)


// Adding typedefs here for code highlighting across all files, consider making a handmade_types.h / handmade_common.h
#include <stdint.h>

#define internal static
#define local_persist static
#define global_variable static
#define Pi32 3.14159265359f
#define Kilobytes(Value) ((Value)*1024LL)
#define Megabytes(Value) (Kilobytes(Value)*1024LL)
#define Gigabytes(Value) (Megabytes(Value)*1024LL)
#define Terabytes(Value) (Gigabytes(Value)*1024LL)

#define ArrayCount(Array) (sizeof(Array) / sizeof((Array)[0]))

#if HANDMADE_SLOW
#define Assert(Expression) if(!(Expression)) {*(int*)0 = 0;}
#else
#define Assert(Expression)
#endif

typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;
typedef int32 bool32;

typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

typedef float real32;
typedef double real64;

inline uint32 SafeTruncateUInt64(uint64 Value)
{
	Assert(Value <= 0xFFFFFFFF);
	uint32 Result = (uint32)Value;
	return(Result);
};

struct game_offscreen_Buffer
{
	// Pixels are always 32-bits wide (Memory Order BB GG RR xx, Little Endian 0x xx RR GG BB)
	void* Memory;
	int Width;
	int Height;
	int Pitch;
};

struct game_sound_output_buffer
{
	int SamplesPerSecond;
	int SampleCount;
	int16* Samples;
};

struct game_button_state
{
	int HalfTransitionCount;
	bool32 EndedDown;
};

struct game_controller_input
{
	bool32 IsConnected;
	bool32 IsAnalog;
	real32 StickAverageX;
	real32 StickAverageY;

	// using union so the following share the same memory space
	// this allows us to access our buttons via index or name
	union
	{
		game_button_state Buttons[12];
		struct
		{	
			game_button_state MoveUp;
			game_button_state MoveDown;
			game_button_state MoveLeft;
			game_button_state MoveRight;

			game_button_state ActionUp;
			game_button_state ActionDown;
			game_button_state ActionLeft;
			game_button_state ActionRight;
			
			game_button_state LeftShoulder;
			game_button_state RightShoulder;

			game_button_state Back;
			game_button_state Start;


			//Place real game buttons above terminator
			game_button_state Terminator;
		};
	};
};

struct game_input
{
	game_controller_input Controllers[5];
};
inline game_controller_input *GetController(game_input* Input, int unsigned ControllerIndex)
{
	Assert(ControllerIndex < ArrayCount(Input->Controllers));
	game_controller_input *Result = &Input->Controllers[ControllerIndex];
	return(Result);
}

struct game_state
{
	int ToneHz;
	int GreenOffset;
	int BlueOffset;
};

struct game_memory
{
	bool32 IsInitialized;
	uint64 PermanentStorageSize;
	void* PermanentStorage; //Required to be cleared to zero at startup
	uint64 TransientStorageSize;
	void* TransientStorage; //Required to be cleared to zero at startup
};

/*
	Services that the platform layer provides to the game.
*/
#if HANDMADE_INTERNAL
// IMPORTANT: These are NOT for doing anything in the shipping game
// They are blocking and the write doesn't protect against lost data!
struct debug_read_file_result
{
	uint32 ContentsSize;
	void* Contents;
};
internal debug_read_file_result DEBUGPlatformReadEntireFile(char *FileName);
internal void DEBUGPlatformFreeFileMemory(void* Memory);
internal bool32 DEBUGPlatformWriteEntireFile(char* FileName, uint32 MemorySize, void* Memory);
#endif






/*
	Services that the game provides to the platform layer.
*/

internal void GameUpdateAndRender(game_memory *Memory, game_input *Input, game_offscreen_Buffer *Buffer, game_sound_output_buffer *SoundBuffer);

#define HANDMADE_H
#endif
