//screen touch
#include <wayland-xdg/seatd/fi_touch_handler.hpp>
void fi_touch_handler::setup(){
    //implement them later
    touchsc_listener.down=[](void *data, struct wl_touch *wl_touch,
                              uint32_t serial, uint32_t time,
                              struct wl_surface *surface,
                              int32_t id, wl_fixed_t x, wl_fixed_t y){};
    touchsc_listener.cancel=[](void *data, struct wl_touch *wl_touch){};
    touchsc_listener.frame=[](void *, struct wl_touch *){};
    touchsc_listener.motion=[](void *, struct wl_touch *, uint32_t, int32_t, wl_fixed_t, wl_fixed_t){};
    touchsc_listener.orientation=[](void *, struct wl_touch *, int32_t, wl_fixed_t) {};
    touchsc_listener.shape=[](void *, struct wl_touch *, int32_t, wl_fixed_t, wl_fixed_t){};
    touchsc_listener.up=[](void *, struct wl_touch *, uint32_t, uint32_t, int32_t){};
      if(touchsc.get()==nullptr){
        exit(2);
    }
    wl_touch_add_listener(touchsc.get(),&touchsc_listener, this);
}