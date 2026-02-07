#ifndef FI_POINTER_H
#define FI_POINTER_H
#include "utils/smpointer.hpp"
#include "wayland-xdg/seatd/eventqueue.hpp"
#include <includeall.hpp>
#include <wayland-client-protocol.h>
class fi_pointer_handler{
	friend class fi_seats_manager;
    wl_pointer_listener pointer_listener{};
	fi_unique<wl_pointer,wl_pointer_release> pointer;
    fi_ref<fi_EventQueue> queue;
    public:
    fi_pointer_handler()=delete;
	 fi_pointer_handler(fi_ref<fi_EventQueue> queue):queue(queue){}
     void setup();
};
#endif