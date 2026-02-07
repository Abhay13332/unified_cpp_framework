#include <string>
#include <wayland-client-protocol.h>
#include <wayland-xdg/wayland-globals/fi_seat_handler.hpp>
void fi_seats_manager::setupDefaultListener(){
       seat_listener.capabilities=[](void *data, struct wl_seat *curr_seat, uint32_t caps){
          auto seatInstance=static_cast<fi_ref<fi_seatData>>(data);
           if((caps & WL_SEAT_CAPABILITY_KEYBOARD) && !seatInstance->keyboard_man.keyboard){
                 seatInstance->keyboard_man.keyboard.reset(wl_seat_get_keyboard(curr_seat));
                 seatInstance->keyboard_man.setup();
           } 
           if((caps & WL_SEAT_CAPABILITY_TOUCH) && !seatInstance->keyboard_man.keyboard){
                  seatInstance->touch_man.touchsc.reset(wl_seat_get_touch(curr_seat));
                  seatInstance->touch_man.setup();
           }
           if((caps & WL_SEAT_CAPABILITY_POINTER) && ! seatInstance->pointer_man.pointer){
                  seatInstance->pointer_man.pointer.reset(wl_seat_get_pointer(curr_seat));
                  seatInstance->pointer_man.setup();
           }

      };
      seat_listener.name=[](void * data, struct wl_seat * curr_seat, const char * name){
            auto seatInstance=static_cast<fi_ref<fi_seatData>>(data);
            seatInstance->name=std::string(name);
      };

}
void fi_seats_manager::set_listener(void (*handler)(void *data, struct wl_seat *curr_seat, uint32_t caps)){
    seat_listener.capabilities=handler;
}
void fi_seats_manager::set_listener(void (*handler)(void * data, struct wl_seat * curr_seat, const char * name)){
    seat_listener.name=handler;
}