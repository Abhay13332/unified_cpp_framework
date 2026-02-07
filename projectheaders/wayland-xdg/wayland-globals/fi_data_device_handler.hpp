#ifndef FI_DATA_DEVICE_HANDLER_HPP
#define FI_DATA_DEVICE_HANDLER_HPP
#include "utils/smpointer.hpp"
#include <cstdint>
#include <includeall.hpp>
#include <wayland-client-protocol.h>
struct fi_data_deviceData{
      fi_unique<wl_data_device,wl_data_device_destroy> data_device;
        uint32_t id;
};
class fi_data_device_manager{
        friend class fi_global_init;

    
      void setDataDevice(wl_data_device* wl_data_device,uint32_t id){
        data_deviceData.data_device.reset(wl_data_device);
        data_deviceData.id=id;
      }
      void commit(){
        
    }
    void removeDataDeivce(uint32_t id){
      if(data_deviceData.id==id){
        data_deviceData.id=-1;
        data_deviceData.data_device.reset(nullptr);
      }
    }
    public:
    fi_data_deviceData data_deviceData;
    


};
#endif