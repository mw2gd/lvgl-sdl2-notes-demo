#ifndef __APP__
#define __APP__

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <lvgl.h>
#include <string>
#include "types.hpp"

//=========================================================
// Application Data Struct
//=========================================================
struct AppData
{
    // App state
    bool running = true;

    // SDL data
    SDL_Window   *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture  *texture = nullptr; 
    SDL_Event    event;
    SdlInput lastInput;
    bool editorFocused = false;

    // Screen data
    int logicalW = -1;
    int logicalH = -1;
    int physicalW = -1;
    int physicalH = -1;
    float renderScale = 1.0f;

    // LVGL data
    std::vector<Note> notes;
    int activeNote = -1;
    lv_obj_t *notesList = nullptr;
    lv_obj_t *editor = nullptr;
    lv_obj_t *keyboard = nullptr;
};

#include "event.hpp"

//=========================================================
// Application Class
//=========================================================

class App
{
public:
    // Constants
    constexpr static int WINDOW_WIDTH = 800;
    constexpr static int WINDOW_HEIGHT = 600;
    constexpr static int WFLAGS = 0;
    constexpr static lv_color_format_t COLORFORMAT = LV_COLOR_FORMAT_ARGB8888;

    // Constructor
    App() {};

    // Public Methods
    bool Startup();
    bool Cleanup();
    void Loop();
private:
    // Private Methods
    bool StartupSdl();
    bool StartupLvgl();
    void BuildNotesUi();
    void AddNote();
    void SelectNote(int index);
    void RefreshNotesList();
    static void AddNoteCB(lv_event_t *event);
    static void SelectNoteCB(lv_event_t *event);
    static void EditorChangedCB(lv_event_t *event);
    static void FlushCB(lv_display_t * disp_drv, const lv_area_t * area, uint8_t * px_map);
    static void TouchCB(lv_indev_t * indev, lv_indev_data_t * data);
    
    // Private members
    AppData data;
    EventHandler handler;
};

#endif
