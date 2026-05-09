#include "event.hpp"
#include "app.hpp"

void EventHandler::Handle(AppData &data)
{
    HandleGeneric(data);
    HandleInput(data);
}

void EventHandler::HandleGeneric(AppData &data)
{
    switch (data.event.type) 
    {
        case SDL_EVENT_QUIT:
            data.running = false;
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            data.running = data.event.window.windowID !=
                SDL_GetWindowID(data.window);
            break;
    }
}

void EventHandler::HandleInput(AppData &data)
{
    // Calculate update flag every event
    bool touchUpdated = false;

    SdlInput input = data.lastInput;
    input.event = (SDL_EventType)data.event.type;
    
    switch (data.event.type)
    {
        case SDL_EVENT_WINDOW_EXPOSED:
        {
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            input.pressed = data.event.button.button == SDL_BUTTON_LEFT;
            input.x = (int16_t)data.event.button.x;
            input.y = (int16_t)data.event.button.y;
            touchUpdated = true;
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            input.pressed = (data.event.button.button == SDL_BUTTON_LEFT) ? false : true;
            input.x = (int16_t)data.event.button.x;
            input.y = (int16_t)data.event.button.y;
            input.dx = 0.0;
            input.dy = 0.0;
            touchUpdated = true;
            break;
        }
        case SDL_EVENT_MOUSE_MOTION:
        {
            input.x = (int16_t)((float)(data.event.motion.x));
            input.y = (int16_t)((float)(data.event.motion.y));
            input.dx = data.event.motion.xrel;
            input.dy = data.event.motion.yrel;
            touchUpdated = input.pressed;
            break;
        }
        case SDL_EVENT_TEXT_INPUT:
        {
            if (data.editorFocused && data.editor && data.event.text.text)
            {
                lv_textarea_add_text(data.editor, data.event.text.text);
            }
            break;
        }
        case SDL_EVENT_KEY_DOWN:
        {
            if (!data.editorFocused || !data.editor) break;

            switch (data.event.key.key)
            {
                case SDLK_BACKSPACE:
                    lv_textarea_delete_char(data.editor);
                    break;
                case SDLK_DELETE:
                    lv_textarea_delete_char_forward(data.editor);
                    break;
                case SDLK_RETURN:
                case SDLK_KP_ENTER:
                    lv_textarea_add_char(data.editor, '\n');
                    break;
                case SDLK_LEFT:
                    lv_textarea_cursor_left(data.editor);
                    break;
                case SDLK_RIGHT:
                    lv_textarea_cursor_right(data.editor);
                    break;
                case SDLK_UP:
                    lv_textarea_cursor_up(data.editor);
                    break;
                case SDLK_DOWN:
                    lv_textarea_cursor_down(data.editor);
                    break;
                default:
                    break;
            }
            break;
        }
    }

    if (touchUpdated)
    {
        data.lastInput = input; // update touch
    }
}
