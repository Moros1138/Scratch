#include "olcPixelGameEngine.h"
#include <windows.h>
#include "GameState.h"
#include <filesystem>

typedef bool (*CreateFunc)(void*, size_t);
typedef bool (*UpdateFunc)(olc::PixelGameEngine* pge, float fElapsedTime);
typedef bool (*DestroyFunc)();
typedef size_t (*GetStateSizeFunc)();
typedef void (*GetStateFunc)(void* ptr);

class Core: public olc::PixelGameEngine
{
public:
    Core()
    {
        sAppName = "Core";
    }

public:
    bool OnUserCreate() override
    {
        std::cout << std::filesystem::current_path() << std::endl;
        last_mod_time = std::filesystem::last_write_time("game.dll");
        return OpenLibrary();
    }

    float fileCheckTimer = 0.0f;
    std::filesystem::file_time_type last_mod_time;

    bool OnUserUpdate(float fElapsedTime) override
    {
        fileCheckTimer += fElapsedTime;
        if(fileCheckTimer > 1.0f)
        {
            fileCheckTimer -= 1.0f;

            auto current_mod_time = std::filesystem::last_write_time("game.dll");
            if(current_mod_time != last_mod_time)
            {
                last_mod_time = current_mod_time;
                CloseLibrary();
                OpenLibrary();
                return true;
            }
        }

        return Update(this, fElapsedTime);
    }

    bool OnUserDestroy()
    {
        Destroy();
        CloseLibrary();
        return true;
    }

    bool OpenLibrary()
    {
        try
        {
            std::filesystem::path source = "game.dll";
            std::filesystem::path destination = "game.hot.dll";

            std::filesystem::copy(source, destination, std::filesystem::copy_options::overwrite_existing);
        } catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }

        library = LoadLibraryA("game.hot.dll");
        if(!library)
        {
            std::cerr << "Failed to load DLL. Error: " << GetLastError() << std::endl;
            return false;
        }

        Create = (CreateFunc)GetProcAddress(library, "Create");
        Update = (UpdateFunc)GetProcAddress(library, "Update");
        Destroy = (DestroyFunc)GetProcAddress(library, "Destroy");
        GetStateSize = (GetStateSizeFunc)GetProcAddress(library, "GetStateSize");
        GetState = (GetStateFunc)GetProcAddress(library, "GetState");

        if(!Create || !Update || !Destroy || !GetStateSize || !GetState)
            return false;

        return Create(pGameState, sizeof(GameState));
    }

    void CloseLibrary()
    {
        if(pGameState)
            delete pGameState;

        pGameState = new char[GetStateSize()];
        GetState(pGameState);

        FreeLibrary(library);

        try
        {
            std::filesystem::path destination = "game.hot.dll";
            std::filesystem::remove(destination);
        } catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
    }

private:
    HMODULE library;

    CreateFunc Create;
    UpdateFunc Update;
    DestroyFunc Destroy;
    GetStateSizeFunc GetStateSize;
    GetStateFunc GetState;

    void* pGameState = nullptr;
};

int main()
{
    Core core;
    if(core.Construct(256, 240, 3, 3))
    {
        core.Start();
    }

    return 0;
}
