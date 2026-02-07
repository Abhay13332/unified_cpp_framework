#include "utils/smpointer.hpp"
#include "wlr-layer-shell-unstable-v1-client-protocol.h"
#include <includeall.hpp>
#include <tuple>
#include <wayland-egl-core.h>
#include <wayland-xdg/wayland-globals/fi_wlr_shell_handler.hpp>


void fi_wlr_layer_manager::configure_listener(){
      layer_surface_listener.configure=[](void * data, zwlr_layer_surface_v1 *surface,
        uint32_t serial, uint32_t width, uint32_t height){
           auto instance =static_cast<fi_ref<std::tuple<int&,int&,wl_egl_window*>>>(data) ;
           std::get<0>(*instance)=width;
           std::get<1>(*instance)=height;
           wl_egl_window_resize(std::get<2>(*instance),width, height,0,0);
           zwlr_layer_surface_v1_ack_configure(surface, serial);

      };
      layer_surface_listener.closed=[](void*data ,zwlr_layer_surface_v1 *surface){

      };
}