#ifndef EGL_WINDOW_HPP
#define EGL_WINDOW_HPP

#include "compositor_init.hpp"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <cstdint>
#include <iostream>
#include <vector>
#include <includeall.hpp>
class fi_egl_display{
    public:
EGLDisplay edpy;
EGLint major{},minor{};
fi_egl_display(fi_disp_reg disp_reg):edpy(eglGetPlatformDisplay(EGL_PLATFORM_WAYLAND_KHR,disp_reg.disp.get(),nullptr)){
    eglInitialize(edpy, &major, &minor);
}

};
class fi_egl_configuration{
    friend class fi_egl_ctx;
    friend class fi_egl_ctx_shared;
    std::vector<EGLConfig> cfg;
    EGLenum egl_api=EGL_OPENGL_API;
    
    EGLint egl_attr[23]={
     EGL_RED_SIZE,        8,
     EGL_GREEN_SIZE,      8,
     EGL_BLUE_SIZE,       8,
     EGL_ALPHA_SIZE,      8,
     EGL_DEPTH_SIZE,      24,
    EGL_STENCIL_SIZE,   8,
    EGL_SAMPLE_BUFFERS, 1,
    EGL_SAMPLES,        4, 
    EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,  // Crucial: Request Desktop OpenGL
    EGL_CONFORMANT,      EGL_OPENGL_BIT,  // Ensures hardware supports GL 4.x
    EGL_SURFACE_TYPE,    EGL_WINDOW_BIT,
    EGL_NONE
          };
    EGLint ctxattr[13] = { 
    EGL_CONTEXT_MAJOR_VERSION, 4,
    EGL_CONTEXT_MINOR_VERSION, 6,
    EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
    // --- New Optional Customizations ---
    EGL_CONTEXT_FLAGS_KHR,   EGL_CONTEXT_OPENGL_FORWARD_COMPATIBLE_BIT_KHR,
    EGL_CONTEXT_PRIORITY_LEVEL_IMG, EGL_CONTEXT_PRIORITY_LEVEL_IMG,
    EGL_CONTEXT_OPENGL_RESET_NOTIFICATION_STRATEGY_KHR, EGL_LOSE_CONTEXT_ON_RESET_KHR,
    EGL_NONE 
};   

    public:  
    void generate_cfg(EGLDisplay egl_disp) {
        eglBindAPI(egl_api);
        int num;
        eglChooseConfig(egl_disp, egl_attr, nullptr, 0, &num);
        if(num==0)[[unlikely]]{
            std::cout <<"something"<< std::endl;
            exit(1);
        }
        cfg=std::vector<EGLConfig>(num); // Initialize with size 'num' and default value 0
        eglChooseConfig(egl_disp, egl_attr, cfg.data(), num, &num);


        
    }
    fi_egl_configuration& increaseGpuPriority(){
        ctxattr[9]=EGL_CONTEXT_PRIORITY_LEVEL_IMG;
        return *this;
        }
    fi_egl_configuration& enableLogging(){
            ctxattr[7]|=EGL_CONTEXT_OPENGL_DEBUG_BIT_KHR;
            return *this;
    }    
    fi_egl_configuration& stencilBits(int32_t stencil_bits){
        egl_attr[11]=stencil_bits;
        return *this;
     }
         
    fi_egl_configuration& colorBits(int32_t color_bits){
        egl_attr[1]=color_bits;
        egl_attr[3]=color_bits;
        egl_attr[5]=color_bits;
        egl_attr[7]=color_bits;
        return *this;

    }   
    fi_egl_configuration& msaaSampleBits(int32_t sample_bits){
            egl_attr[14]=sample_bits;
        return *this;
        }
    fi_egl_configuration& toggleMsaa(){
        egl_attr[13]=!egl_attr[13];
        return *this;
    }   
    fi_egl_configuration& depthBits(int32_t depth_bits){
        egl_attr[9]=depth_bits;
        return *this;
    }
    fi_egl_configuration& set_ES(){
        egl_attr[17]=EGL_OPENGL_ES3_BIT;
        egl_attr[19]=EGL_OPENGL_ES3_BIT;
        egl_api=EGL_OPENGL_ES_API;
        return *this;
    }




    
};

#endif