#ifndef FI_WLR_LAYER_HANDLER_HPP
#define FI_WLR_LAYER_HANDLER_HPP
#include "utils/smpointer.hpp"
#include "wlr-layer-shell-unstable-v1-client-protocol.h"
#include <cstddef>
#include <cstdint>
#include <includeall.hpp>
struct fi_wlr_layerData{
    fi_unique<zwlr_layer_shell_v1,zwlr_layer_shell_v1_destroy> wlr_layer_shell;
    uint32_t id;
    
};
class fi_wlr_layer_manager{
        friend class fi_global_init;

      void setWlrLayer(zwlr_layer_shell_v1* layer_shell,uint32_t id){
        wlr_layerData.wlr_layer_shell.reset(layer_shell);
        wlr_layerData.id=id;
      }
      void configure_listener();
      void commit(){
        configure_listener(); 
    }
    void removeWlrLayer(uint32_t id){
      if(wlr_layerData.id==id){
        wlr_layerData.wlr_layer_shell.reset(nullptr);
        wlr_layerData.id=-1;
        
      }
    }
    public:
    fi_wlr_layerData wlr_layerData;
    zwlr_layer_surface_v1_listener layer_surface_listener{};
    void configure_layer(fi_ref<zwlr_layer_surface_v1> layer_surf,fi_ref<std::tuple<int&,int&,wl_egl_window*>> data){
    zwlr_layer_surface_v1_add_listener(layer_surf, &layer_surface_listener, data);

    };

};
#endif