#ifndef FI_TOUCH_HANDLER_HPP
#define FI_TOUCH_HANDLER_HPP
#include "utils/smpointer.hpp"
#include "wayland-xdg/seatd/eventqueue.hpp"
#include <includeall.hpp>
#include <wayland-client-protocol.h>
class fi_touch_handler{
friend class fi_seats_manager;
wl_touch_listener touchsc_listener{};
fi_unique<wl_touch, wl_touch_destroy> touchsc;
fi_ref<fi_EventQueue> queue;
public:
fi_touch_handler()=delete;
fi_touch_handler(fi_ref<fi_EventQueue> queue):queue(queue){}
void setup();


};
#endif