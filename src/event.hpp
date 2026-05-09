#ifndef __EVENT__
#define __EVENT__

#include <lvgl.h>
#include "types.hpp"

struct AppData;

class EventHandler
{
public:
    // Constants
    static constexpr lv_event_code_t LV_EVENT_RAW_INPUT =
        (lv_event_code_t)(LV_EVENT_LAST + 1);
    // Constructor
    EventHandler() {};
    // Public methods
    void Handle(AppData &data);
private:
    // Private methods
    void HandleGeneric(AppData &data);
    void HandleInput(AppData &data);
};

#endif
