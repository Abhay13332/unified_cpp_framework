#ifndef FI_WL_OUTPUT_HPP
#define FI_WL_OUTPUT_HPP

#include <cstdint>
#include <includeall.hpp>
#include <string>
#include <utils/smpointer.hpp>
#include <utils/processing_state.hpp>

#include <wayland-client-protocol.h>

struct fi_wl_output{
    uint32_t processState=FI_STATE_NOTINIT;
    
    uint32_t id;
    int32_t compositorRelativeposX;
    int32_t compositorRelativeposY;
    int32_t pixelWidth;
    int32_t pixelHeight;
    int32_t refreshRate;
    int32_t physicalWidth;
    int32_t physicalHeight;
    int32_t subPixel;
    int32_t rotation;
    int32_t scale;
    std::string description;
    std::string name;
    fi_unique<wl_output,wl_output_destroy> wl_output;
};
class fi_wl_output_listener{
    friend class fi_wl_output_manager;
    wl_output_listener Wl_outputListener{};
    fi_wl_output_listener(){
        setOutputListeners();
    }
    void setOutputListeners(){
        
        Wl_outputListener.geometry=[](void *data, struct wl_output *, int32_t x, int32_t y, int32_t physicalWidth, int32_t physicalHeight, int32_t subPixel, const char *, const char *, int32_t rotation) {
           auto wl_output_instance=static_cast<fi_ref<fi_wl_output>>(data);
           
           wl_output_instance->compositorRelativeposX=x;
           wl_output_instance->compositorRelativeposY=y;
           wl_output_instance->physicalHeight=physicalHeight;
           wl_output_instance->physicalWidth=physicalWidth;
           wl_output_instance->subPixel=subPixel;
           wl_output_instance->rotation=rotation;
           wl_output_instance->processState=FI_STATE_CHANGING;

        };
        Wl_outputListener.description=[](void *data, struct wl_output *, const char *descript){
           auto wl_output_instance=static_cast<fi_ref<fi_wl_output>>(data);
            wl_output_instance->description=std::string(descript);
        };
        Wl_outputListener.name=[](void *data, struct wl_output *, const char *name){
           auto wl_output_instance=static_cast<fi_ref<fi_wl_output>>(data);
           wl_output_instance->name=std::string(name);
        };
        Wl_outputListener.scale=[](void *data, struct wl_output *, int32_t scale){
             auto wl_output_instance=static_cast<fi_ref<fi_wl_output>>(data);  
             wl_output_instance->scale=scale;

            };
        Wl_outputListener.mode=[](void *data, struct wl_output *wl_output,
        uint32_t flags, int32_t width, int32_t height, int32_t refresh){
         
           if(flags & WL_OUTPUT_MODE_CURRENT) {
            auto wl_output_instance=static_cast<fi_ref<fi_wl_output>>(data);
            wl_output_instance->refreshRate=refresh;
            wl_output_instance->pixelHeight=height;
            wl_output_instance->pixelWidth=width;
          } 
        };
        Wl_outputListener.done=[](void *data, struct wl_output *){
            auto wl_output_instance=static_cast<fi_wl_output*>(data);
            wl_output_instance->processState=FI_STATE_CHANGED;  
        };
     

        
    }
};
class fi_wl_output_manager{
    friend class fi_global_init;
    fi_wl_output currOutput;
    std::vector<fi_wl_output> wlOutputs;
    fi_wl_output_listener outputListener;
    void setWlOutputData(wl_output* wl_output,uint32_t id){
        currOutput.wl_output.reset(wl_output);
        currOutput.id=id;
    }
    void commitOutput(){
        wl_output_add_listener(currOutput.wl_output.get(), &outputListener.Wl_outputListener, &currOutput);
        wlOutputs.emplace_back(std::move(currOutput));
        currOutput=fi_wl_output();
    }
    void removeOutput(uint32_t id){
        for(int i=0;i<wlOutputs.size();i++){
            if(wlOutputs[i].id==id){
                wlOutputs.erase(wlOutputs.begin()+i);
                break;
            }
        }
    }
    void removeOutput(fi_ref<wl_output> output){
         for(int i=0;i<wlOutputs.size();i++){
            if(wlOutputs[i].wl_output.get()==output){
                wlOutputs.erase(wlOutputs.begin()+i);
                break;
            }
        }
    }

};

#endif