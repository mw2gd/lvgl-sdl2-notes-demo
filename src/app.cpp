
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <lvgl.h>
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include "app.hpp"
#include "macros.hpp"

//=========================================================
// App Public Methods
//=========================================================

bool App::Startup()
{
    if (!StartupSdl()) return false;
    if (!StartupLvgl()) return false;
    BuildNotesUi();
    return true;
}

bool App::Cleanup()
{
    if (data.texture)  SDL_DestroyTexture(data.texture);
    if (data.renderer) SDL_DestroyRenderer(data.renderer);
    if (data.window)   SDL_DestroyWindow(data.window);
    SDL_Quit();
    return true;
}

//=========================================================
// App Private Methods
//=========================================================

bool App::StartupSdl()
{
    // initialize sdl
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        DEBUG_PRINT("SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }
    
    // initialize window and default sdl renderer for platform
    if (!SDL_CreateWindowAndRenderer("Notes", WINDOW_WIDTH, WINDOW_HEIGHT, WFLAGS,
        &data.window, &data.renderer))
    {
        DEBUG_PRINT("SDL_CreateWindowAndRenderer failed: %s\n", SDL_GetError());
        return false;
    }

    // do not proceed if window is null
    if (data.window == nullptr)
    {
        if (data.renderer != nullptr)
        { // free resources on exit
            SDL_DestroyRenderer(data.renderer);
        }
        DEBUG_PRINT("sdl window is null\n");
        return false;
    }

    // do not proceed if renderer is null
    if (data.renderer == nullptr)
    {
        if (data.window != nullptr)
        { // free resources on exit
            SDL_DestroyWindow(data.window);
        }
        DEBUG_PRINT("sdl renderer is null\n");
        return false;
    }

    // set vsync and window position
    SDL_SetRenderVSync(data.renderer, 1);
    SDL_SetWindowPosition(data.window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_SetWindowResizable(data.window, false);
    SDL_SetWindowMinimumSize(data.window, WINDOW_WIDTH, WINDOW_HEIGHT);
    SDL_SetWindowMaximumSize(data.window, WINDOW_WIDTH, WINDOW_HEIGHT);
    SDL_StartTextInput(data.window);

    // Keep LVGL, SDL input, and rendering in the same fixed coordinate space.
    data.renderScale = 1.0f;
    SDL_GetWindowSize(data.window, &data.logicalW, &data.logicalH);
    data.physicalW = data.logicalW;
    data.physicalH = data.logicalH;

    // Create texture where lvgl graphics will be rendered to
    data.texture = SDL_CreateTexture(data.renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        data.physicalW,
        data.physicalH);

    // do not proceed if texture is null
    if (data.texture == nullptr)
    {
        if (data.window != nullptr)
        { // free resources on exit
            SDL_DestroyWindow(data.window);
        }
        if (data.renderer != nullptr)
        { // free resources on exit
            SDL_DestroyRenderer(data.renderer);
        }
        DEBUG_PRINT("sdl texture is null\n");
        return false; 
    }

    return true;
}

bool App::StartupLvgl()
{
    lv_init();

    // Assign tick function to lvgl
    auto getTicks = []() -> unsigned int {
        return (unsigned int)SDL_GetTicks();
    };
    lv_tick_set_cb(getTicks);
    lv_delay_set_cb(SDL_Delay);

    // Create a display and set the flush_cb
    lv_display_t * disp = lv_display_create(data.logicalW, data.logicalH);
    lv_display_set_user_data(disp, &data);
    lv_display_set_flush_cb(disp, FlushCB);
    lv_display_set_dpi(disp, 96);
    lv_display_set_antialiasing(disp, true);

    // Two buffers screen sized buffer for double buffering.
    // Both LV_DISPLAY_RENDER_MODE_DIRECT and LV_DISPLAY_RENDER_MODE_FULL works
    const int buf_size = data.logicalW * data.logicalH * LV_COLOR_FORMAT_GET_SIZE(COLORFORMAT);
    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t *buf_1 = new uint8_t[buf_size];
    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t *buf_2 = new uint8_t[buf_size];
    lv_display_set_buffers(disp, buf_1, buf_2, buf_size, LV_DISPLAY_RENDER_MODE_DIRECT);

    // Register at least one display before you register any input devices
    lv_indev_t * touchdev = lv_indev_create();
    lv_indev_set_type(touchdev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_user_data(touchdev, &data);
    lv_indev_set_read_cb(touchdev, TouchCB);

    return true;
}

void App::BuildNotesUi()
{
    lv_obj_t *screen = lv_screen_active();
    lv_obj_clean(screen);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0xf6f7f9), LV_PART_MAIN);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(screen, LV_SCROLLBAR_MODE_OFF);

    lv_obj_t *root = lv_obj_create(screen);
    lv_obj_remove_flag(root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(root, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_border_width(root, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(root, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(root, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(root, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_flex_flow(root, LV_FLEX_FLOW_COLUMN);

    lv_obj_t *header = lv_obj_create(root);
    lv_obj_remove_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_width(header, LV_PCT(100));
    lv_obj_set_height(header, 64);
    lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(header, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_hor(header, 18, LV_PART_MAIN);
    lv_obj_set_style_pad_ver(header, 10, LV_PART_MAIN);
    lv_obj_set_style_bg_color(header, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(header, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *title = lv_label_create(header);
    lv_label_set_text(title, "Notes");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_set_style_text_color(title, lv_color_hex(0x1f2933), LV_PART_MAIN);

    lv_obj_t *addButton = lv_button_create(header);
    lv_obj_set_size(addButton, 44, 44);
    lv_obj_set_style_radius(addButton, 22, LV_PART_MAIN);
    lv_obj_set_style_bg_color(addButton, lv_color_hex(0x2563eb), LV_PART_MAIN);
    lv_obj_add_event_cb(addButton, AddNoteCB, LV_EVENT_CLICKED, this);

    lv_obj_t *addLabel = lv_label_create(addButton);
    lv_label_set_text(addLabel, LV_SYMBOL_PLUS);
    lv_obj_center(addLabel);

    lv_obj_t *body = lv_obj_create(root);
    lv_obj_remove_flag(body, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_width(body, LV_PCT(100));
    lv_obj_set_flex_grow(body, 1);
    lv_obj_set_style_border_width(body, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(body, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(body, 16, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(body, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_pad_column(body, 16, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(body, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    data.notesList = lv_obj_create(body);
    lv_obj_set_width(data.notesList, 220);
    lv_obj_set_height(data.notesList, LV_PCT(100));
    lv_obj_set_style_radius(data.notesList, 8, LV_PART_MAIN);
    lv_obj_set_style_border_width(data.notesList, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(data.notesList, lv_color_hex(0xd8dee8), LV_PART_MAIN);
    lv_obj_set_style_pad_all(data.notesList, 8, LV_PART_MAIN);
    lv_obj_set_style_bg_color(data.notesList, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_flex_flow(data.notesList, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(data.notesList, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    lv_obj_t *editorPane = lv_obj_create(body);
    lv_obj_remove_flag(editorPane, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_width(editorPane, 0);
    lv_obj_set_flex_grow(editorPane, 1);
    lv_obj_set_height(editorPane, LV_PCT(100));
    lv_obj_set_style_border_width(editorPane, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(editorPane, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(editorPane, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(editorPane, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_pad_row(editorPane, 12, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(editorPane, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_flex_flow(editorPane, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(editorPane, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    data.editor = lv_textarea_create(editorPane);
    lv_obj_set_flex_grow(data.editor, 1);
    lv_obj_set_width(data.editor, LV_PCT(100));
    lv_textarea_set_placeholder_text(data.editor, "Write a note...");
    lv_textarea_set_one_line(data.editor, false);
    lv_obj_set_style_radius(data.editor, 8, LV_PART_MAIN);
    lv_obj_set_style_border_width(data.editor, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(data.editor, lv_color_hex(0xd8dee8), LV_PART_MAIN);
    lv_obj_set_style_pad_all(data.editor, 14, LV_PART_MAIN);
    lv_obj_add_event_cb(data.editor, EditorChangedCB, LV_EVENT_VALUE_CHANGED, this);
    lv_obj_add_event_cb(data.editor, EditorChangedCB, LV_EVENT_FOCUSED, this);
    lv_obj_add_event_cb(data.editor, EditorChangedCB, LV_EVENT_DEFOCUSED, this);

    data.keyboard = lv_keyboard_create(editorPane);
    lv_obj_set_width(data.keyboard, LV_PCT(100));
    lv_obj_set_height(data.keyboard, 180);
    lv_keyboard_set_textarea(data.keyboard, data.editor);

    AddNote();
}

void App::AddNote()
{
    char title[32];
    std::snprintf(title, sizeof(title), "Note %zu", data.notes.size() + 1);
    data.notes.push_back(Note{title, ""});
    SelectNote((int)data.notes.size() - 1);
}

void App::SelectNote(int index)
{
    if (index < 0 || index >= (int)data.notes.size()) return;

    data.activeNote = index;
    lv_textarea_set_text(data.editor, data.notes[index].content.c_str());
    RefreshNotesList();
}

void App::RefreshNotesList()
{
    if (!data.notesList) return;

    lv_obj_clean(data.notesList);

    for (int i = 0; i < (int)data.notes.size(); ++i)
    {
        lv_obj_t *button = lv_button_create(data.notesList);
        lv_obj_set_width(button, LV_PCT(100));
        lv_obj_set_height(button, 44);
        lv_obj_set_style_radius(button, 6, LV_PART_MAIN);
        lv_obj_set_style_bg_color(button,
            i == data.activeNote ? lv_color_hex(0xdbeafe) : lv_color_hex(0xffffff),
            LV_PART_MAIN);
        lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
        lv_obj_set_user_data(button, (void *)(intptr_t)i);
        lv_obj_add_event_cb(button, SelectNoteCB, LV_EVENT_CLICKED, this);

        lv_obj_t *label = lv_label_create(button);
        lv_label_set_text(label, data.notes[i].noteName.c_str());
        lv_obj_set_style_text_color(label, lv_color_hex(0x1f2933), LV_PART_MAIN);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 8, 0);
    }
}

void App::AddNoteCB(lv_event_t *event)
{
    App *app = (App *)lv_event_get_user_data(event);
    if (app) app->AddNote();
}

void App::SelectNoteCB(lv_event_t *event)
{
    App *app = (App *)lv_event_get_user_data(event);
    lv_obj_t *target = (lv_obj_t *)lv_event_get_target(event);
    if (!app || !target) return;

    app->SelectNote((int)(intptr_t)lv_obj_get_user_data(target));
}

void App::EditorChangedCB(lv_event_t *event)
{
    App *app = (App *)lv_event_get_user_data(event);
    if (!app || app->data.activeNote < 0) return;

    lv_event_code_t code = lv_event_get_code(event);
    if (code == LV_EVENT_FOCUSED)
    {
        app->data.editorFocused = true;
        return;
    }
    if (code == LV_EVENT_DEFOCUSED)
    {
        app->data.editorFocused = false;
        return;
    }
    if (code != LV_EVENT_VALUE_CHANGED) return;

    const char *text = lv_textarea_get_text(app->data.editor);
    Note &note = app->data.notes[app->data.activeNote];
    note.content = text ? text : "";

    std::string firstLine = note.content.substr(0, note.content.find('\n'));
    firstLine.erase(firstLine.begin(), std::find_if(firstLine.begin(), firstLine.end(), [](unsigned char c) {
        return c != ' ' && c != '\t' && c != '\r';
    }));
    if (!firstLine.empty())
    {
        note.noteName = firstLine.substr(0, 24);
    }
    else if (note.noteName.empty())
    {
        note.noteName = "Untitled";
    }

    app->RefreshNotesList();
}

void App::Loop()
{
    while (data.running)
    {
        // Event processing
        // Wait until event or timeout
        if (SDL_WaitEventTimeout(&data.event, 16))
        {
            handler.Handle(data);
        }

        // Call LVGL's timer handler to process UI events
        // and refresh
        lv_timer_handler();
    }
}

//=========================================================
// App Callbacks
//=========================================================

void App::FlushCB(lv_display_t * disp_drv, const lv_area_t * area, uint8_t * px_map)
{
    AppData *data = (AppData*)lv_display_get_user_data(disp_drv);
    if (!data) return;

    SDL_RenderClear(data->renderer);
    SDL_UpdateTexture(data->texture, NULL, px_map, data->logicalW * 4/*4 bytes per pixel (ARGB8888)*/);
    SDL_RenderTexture(data->renderer, data->texture, NULL, NULL);
    
    if(lv_display_flush_is_last(disp_drv)) {
        SDL_RenderPresent(data->renderer);
    }
    
    /*IMPORTANT!!!
     *Inform the graphics library that you are ready with the flushing*/
    lv_display_flush_ready(disp_drv);
}

void App::TouchCB(lv_indev_t * indev, lv_indev_data_t * indevData)
{
    AppData *data = (AppData*)lv_indev_get_user_data(indev);
    if (!data) return;

    SdlInput input = data->lastInput;

    /*Store the collected data*/
    indevData->point.x = input.x;
    indevData->point.y = input.y;
    indevData->state = input.pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}
