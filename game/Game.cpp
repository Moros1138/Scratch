#include "Game.h"

#ifdef __cplusplus
extern "C" {
#endif

GameState state = {0};

bool Create(void* ptr, size_t size)
{
    std::cout << "INFO: Create\n";
    if(ptr && size == sizeof(GameState))
    {
        std::cout << "INFO: Valid GameState. Restoring.\n";
        memcpy(&state, ptr, size);
    }
    else
    {
        std::cout << "INFO: Missing valid GameState. Reset to defaults.\n";
    }

    state.b++;
    return true;
}

float calculateWave(float time, float period)
{
    return std::fmodf(time, period) / period;
}

bool Update(olc::PixelGameEngine* pge, float fElapsedTime)
{
    state.timeTracker += fElapsedTime;
    float t = calculateWave(state.timeTracker, 2.0f);
    float alpha;

    if(t < 0.5f)
    {
        alpha = 2.0f * t;
    }
    else
    {
        alpha = 2.0f * (1.0f - t);
    }

    // pge->Clear(olc::PixelF(1.0f, 0, 0, alpha));
    // pge->Clear(olc::PixelF(0, 1.0f, 0, alpha));
    pge->Clear(olc::PixelF(0, 0, 1.0f, alpha));

    pge->DrawString(10, 10, "Hello");
    return !pge->GetKey(olc::Key::ESCAPE).bPressed;
}

bool Destroy()
{
    state.b++;
    std::cout << "INFO: Destroy\n";
    return true;
}

size_t GetStateSize()
{
    return sizeof(state);
}

void GetState(void* ptr)
{
    memcpy(ptr, (void*)&state, sizeof(state));
}

#ifdef __cplusplus
}
#endif
