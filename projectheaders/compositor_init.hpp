#ifndef COMPOSITOR_INIT_HPP
#define COMPOSITOR_INIT_HPP
#include "utils/smpointer.hpp"
#include "wayland-xdg/seatd/eventqueue.hpp"
#include <includeall.hpp>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-xdg/wayland-globals/fi_comp_handler.hpp>
#include <wayland-xdg/wayland-globals/fi_data_device_handler.hpp>
#include <wayland-xdg/wayland-globals/fi_seat_handler.hpp>
#include <wayland-xdg/wayland-globals/fi_xdg_handler.hpp>
#include <wayland-xdg/wayland-globals/fi_subcomp_handler.hpp>
#include <wayland-xdg/wayland-globals/fi_wlr_shell_handler.hpp>

struct fi_globals{
   fi_seats_manager seat_man;
   fi_subcomp_manager subcomp_man;
   fi_comp_manager comp_man;
   fi_xdg_shell_manager xdg_shell_man;
   fi_data_device_manager data_device_man;
   fi_wlr_layer_manager wlr_layer_man;
   fi_globals(fi_ref<fi_EventQueue> queue):seat_man(queue){}
   fi_globals()=delete;


};
 

class fi_disp_reg{
  public:
  fi_unique<wl_display, wl_display_disconnect> disp;
  fi_unique<wl_registry, wl_registry_destroy> reg;
  
  fi_disp_reg(const char* disp_name=nullptr){
    disp.reset(wl_display_connect(disp_name));
    reg.reset(wl_display_get_registry(disp.get()));


  }
  void commit(fi_ref<wl_registry_listener> reg_listener,fi_ref<fi_globals> data) const{
  
    wl_registry_add_listener(reg.get(), reg_listener, data);

  }
  void roundtrip() const{
    wl_display_roundtrip(disp.get());
  }

};
class fi_global_init{
  wl_registry_listener reg_list{};
  fi_ref<fi_globals> globals;
  fi_ref<fi_disp_reg> disp_reg;
  public:
  fi_global_init()=delete;
  
  fi_global_init(fi_ref<fi_globals> globals,fi_ref<fi_disp_reg> disp_reg):globals(globals),disp_reg(disp_reg){
    setDefaultListener(); 

  }
  void initglobals(){
    
    disp_reg->commit(&reg_list, globals);
    disp_reg->roundtrip();
  };
  void setDefaultListener();  

};

#endif

