#include "utils/smpointer.hpp"
#include <compositor_init.hpp>
void fi_global_init::setDefaultListener(){
   reg_list.global=[](void* data, struct wl_registry* reg, uint32_t id, const char* global_name, uint32_t ver)->void{
      auto globals =static_cast<fi_ref<fi_globals>>(data);
      if(!strcmp(global_name,xdg_wm_base_interface.name)){
          globals->xdg_shell_man.setXdgShell(static_cast<xdg_wm_base*>(wl_registry_bind(reg, id, &xdg_wm_base_interface ,ver)),id);
          globals->xdg_shell_man.commit();
         }
      if(!strcmp(global_name,wl_compositor_interface.name)){
         globals->comp_man.setComp(static_cast<wl_compositor*>(wl_registry_bind(reg, id, &wl_compositor_interface, ver)), id);
         globals->comp_man.commit();
      }   
      if(!strcmp(global_name,wl_seat_interface.name)){
         globals->seat_man.setCurrSeat(static_cast<wl_seat*>(wl_registry_bind(reg,id,&wl_seat_interface,ver)), id);
         globals->seat_man.commitSeat();
      }
      if(!strcmp(global_name,wl_subcompositor_interface.name)){
         auto data=static_cast<wl_subcompositor*>(wl_registry_bind(reg,id,&wl_subcompositor_interface,ver));
         
         globals->subcomp_man.setSubComp(data, id);
         globals->subcomp_man.commit();
      }
       if(!strcmp(global_name,wl_data_device_interface.name)){
         globals->data_device_man.setDataDevice(static_cast<wl_data_device*>(wl_registry_bind(reg,id,&wl_data_device_interface,ver)), id);
         globals->data_device_man.commit();
      }
      if(!strcmp(global_name,zwlr_layer_shell_v1_interface.name)){
         globals->wlr_layer_man.setWlrLayer(static_cast<zwlr_layer_shell_v1*>(wl_registry_bind(reg,id,&zwlr_layer_shell_v1_interface,ver)), id);
         globals->wlr_layer_man.commit();
      }

   };
   reg_list.global_remove=[](void * data, struct wl_registry *, uint32_t id)->void{
      auto globals=static_cast<fi_ref<fi_globals>>(data);
      globals->data_device_man.removeDataDeivce(id);
      globals->comp_man.removeComp(id);
      globals->subcomp_man.removeSubComp(id);
      globals->seat_man.removeSeat(id);
      globals->wlr_layer_man.removeWlrLayer(id);
      globals->xdg_shell_man.remove(id);
   };
   
}