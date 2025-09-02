#ifndef GAME_H
#define GAME_H

#include "olcPixelGameEngine.h"
#include "GameState.h"

#ifdef __cplusplus
extern "C" {
#endif

extern __declspec(dllexport) bool Create(void* ptr, size_t size);
extern __declspec(dllexport) bool Update(olc::PixelGameEngine* pge, float fElapsedTime);
extern __declspec(dllexport) bool Destroy();
extern __declspec(dllexport) size_t GetStateSize();
extern __declspec(dllexport) void GetState(void* ptr);

#ifdef __cplusplus
}
#endif

#endif // GAME_H
