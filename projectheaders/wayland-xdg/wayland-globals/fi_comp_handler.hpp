#ifndef FI_COMP_HANDLER_HPP
#define FI_COMP_HANDLER_HPP
#include "utils/smpointer.hpp"
#include <cstdint>
#include <wayland-client-protocol.h>
struct fi_compData{
    fi_unique<wl_compositor, wl_compositor_destroy> wl_comp;
    uint32_t id=-1;
};
class fi_surface_listener{
  wl_surface_listener surf_listener;
  void setDefault(){
        surf_listener.enter=[](void *data, struct wl_surface * surface, struct wl_output *output){

        };
        surf_listener.leave=[](void *, struct wl_surface *, struct wl_output *){

        };

  }
};
class fi_comp_manager{
    friend class fi_global_init;
    void setComp(wl_compositor*comp,uint32_t id){
        wl_compData.wl_comp.reset(comp);
        wl_compData.id=id;
    }
    void commit(){
        
    }
    void removeComp(uint32_t id){
        if(id==wl_compData.id){
            wl_compData.wl_comp.reset(nullptr);
            wl_compData.id=-1;
        }
    }
    public:
    fi_compData wl_compData;
    // fi_surface_listener 
    
};
#endif