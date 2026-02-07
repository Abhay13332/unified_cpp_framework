#ifndef FI_SUBCOMP_HANDLER_HPP
#define FI_SUBCOMP_HANDLER_HPP
#include "utils/smpointer.hpp"
#include <cstdint>
#include <includeall.hpp>
#include <iostream>
#include <ostream>
#include <unistd.h>
#include <wayland-client-protocol.h>
struct fi_subcompData{
      fi_unique<wl_subcompositor,wl_subcompositor_destroy> subcomp;
      uint32_t id;
};
class fi_subcomp_manager{
        friend class fi_global_init;
    
      void setSubComp(wl_subcompositor* sub_comp,uint32_t id){
        
        subcompData.subcomp.reset(sub_comp);
        subcompData.id=id;
     
        
       
    }
    void commit(){
        
    }
    void removeSubComp(uint32_t id){
      if(subcompData.id==id){
       
        subcompData.subcomp.reset(nullptr);
        subcompData.id=-1;
      }
    }
    public:
    fi_subcompData subcompData;
   

};
#endif