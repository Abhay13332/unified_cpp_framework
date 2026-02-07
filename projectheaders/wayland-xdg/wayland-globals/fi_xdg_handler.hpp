#ifndef FI_XDG_HANDLER_HPP
#define FI_XDG_HANDLER_HPP
// #include "compositor_init.hpp"
#include "utils/smpointer.hpp"
#include "xdg-shell-client-protocol.h"

#include <concepts>
#include <cstdint>
#include <includeall.hpp>
#include <wayland-util.h>
struct fi_xdg_shellData{
    fi_unique<xdg_wm_base,xdg_wm_base_destroy>xdg_shell;
    uint32_t id;
};
struct fi_xdg_surface_state{

    int height;
    int width;
    int isConfigurationNeeded;
    int serial;
    fi_xdg_surface_state():height(0),width(0),isConfigurationNeeded(0),serial(0){}
    

};
enum fi_standard_surf_state_enum{
    FI_XDG_STANDARD_RESET=0,
    FI_XDG_STANDARD_MAXIMIZE=1,
    FI_XDG_STANDARD_FULLSCREEN=1<<1,
    FI_XDG_STANDARD_RESIZING=1<<2,
    FI_XDG_STANDARD_ACTIVATED=1<<3,
    FI_XDG_STANDARD_SUSPENDED=1<<4,
    FI_XDG_STANDARD_TILED_LEFT=1<<5,
    FI_XDG_STANDARD_TILED_RIGHT=1<<6,
    FI_XDG_STANDARD_TILED_TOP=1<<7,
    FI_XDG_STANDARD_TILED_BOTTOM=1<<8,
    FI_XDG_STANDARD_CONSTRAINED_LEFT=1<<9,
    FI_XDG_STANDARD_CONSTRAINED_RIGHT=1<<10,
    FI_XDG_STANDARD_CONSTRAINED_TOP=1<<11,
    FI_XDG_STANDARD_CONSTRAINED_BOTTOM=1<<12,
    FI_XDG_STANDARD_NEEDS_CLOSE=1<<13,

};
enum fi_xdg_standard_surf_wm_cap{
         FI_XDG_TOPLEVEL_WM_CAPABILITIES_WINDOW_MENU=1,
         FI_XDG_TOPLEVEL_WM_CAPABILITIES_MAXIMIZE=1<<1,
         FI_XDG_TOPLEVEL_WM_CAPABILITIES_FULLSCREEN=1<<2,
         FI_XDG_TOPLEVEL_WM_CAPABILITIES_MINIMIZE=1<<3,
};
struct fi_xdg_standard_surf_state:fi_xdg_surface_state{
    uint32_t state;
    uint32_t max_height_pos;
    uint32_t max_width_pos;
    uint32_t capabilities;
    fi_xdg_standard_surf_state():state(0),max_width_pos(0),max_height_pos(0),capabilities(0){}
    
};
struct fi_xdg_popup_surface_state:fi_xdg_surface_state{
        int32_t x;
        int32_t y;
        int32_t needClose;

};

class fi_xdg_surfaces_listener{
    friend class fi_xdg_standard_surface;
    friend class fi_xdg_popup_surface;
    friend class fi_xdg_surface;
    xdg_surface_listener xsurfListener;
    xdg_toplevel_listener surfStandardListener;
    xdg_popup_listener surfPopupListener;
    // fi_xdg_surfaces_listener()=delete;
   
   
    void configure_xsurf_listener(){
        xsurfListener.configure=[](void * data, struct xdg_surface *xdg_surf, uint32_t serial)->void{
            auto xsurf_state=static_cast<fi_ref<fi_xdg_surface_state>>(data);
            xsurf_state->serial=serial;
            // xdg_surface_ack_configure(xdg_surf,serial);
        };

    }
    void configure_xdg_stabdard_surf_listener(){
        surfStandardListener.configure=[](void *data, struct xdg_toplevel *, int32_t width, int32_t height, struct wl_array *states){
            auto standard_surf_state=static_cast<fi_ref<fi_xdg_standard_surf_state>>(data);
           standard_surf_state->isConfigurationNeeded=1;
           if(height)standard_surf_state->height=height;
           if(width)standard_surf_state->width=width;
           standard_surf_state->state=FI_XDG_STANDARD_RESET;
           
         
        for ( uint32_t* curr = (uint32_t*)(states)->data;
     (states)->size != 0 &&
     curr < (uint32_t*)((const char *)(states)->data + (states)->size);
     (curr)++){
            switch (static_cast<xdg_toplevel_state>(*curr)){

            case XDG_TOPLEVEL_STATE_MAXIMIZED:
                    standard_surf_state->state|=FI_XDG_STANDARD_MAXIMIZE;
                    break;
            case XDG_TOPLEVEL_STATE_FULLSCREEN:
                    standard_surf_state->state|=FI_XDG_STANDARD_FULLSCREEN;
                    break;
            case XDG_TOPLEVEL_STATE_RESIZING:
                    standard_surf_state->state|=FI_XDG_STANDARD_RESIZING;
                    break;
            case XDG_TOPLEVEL_STATE_ACTIVATED:
                     standard_surf_state->state|=FI_XDG_STANDARD_ACTIVATED;
                    break;
            case XDG_TOPLEVEL_STATE_TILED_LEFT:
                     standard_surf_state->state|=FI_XDG_STANDARD_TILED_LEFT;
                    break;
            case XDG_TOPLEVEL_STATE_TILED_RIGHT:
                     standard_surf_state->state|=FI_XDG_STANDARD_TILED_RIGHT;
                    break;
            case XDG_TOPLEVEL_STATE_TILED_TOP:
                     standard_surf_state->state|=FI_XDG_STANDARD_TILED_TOP;
                    break;
            case XDG_TOPLEVEL_STATE_TILED_BOTTOM:
                     standard_surf_state->state|=FI_XDG_STANDARD_TILED_BOTTOM;
                    break;
            case XDG_TOPLEVEL_STATE_SUSPENDED:
                     standard_surf_state->state|=FI_XDG_STANDARD_SUSPENDED;
                    break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_LEFT:
                     standard_surf_state->state|=FI_XDG_STANDARD_CONSTRAINED_LEFT;
                    break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_RIGHT:
                     standard_surf_state->state|=FI_XDG_STANDARD_CONSTRAINED_RIGHT;
                    break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_TOP:
                     standard_surf_state->state|=FI_XDG_STANDARD_CONSTRAINED_TOP;
                    break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_BOTTOM:
                 standard_surf_state->state|=FI_XDG_STANDARD_CONSTRAINED_BOTTOM;
                    break;
            
            }
     };
    
    };
    surfStandardListener.close=[](void *data, struct xdg_toplevel *){
           auto standard_surf_state=static_cast<fi_ref<fi_xdg_standard_surf_state>>(data);
           standard_surf_state->state|=FI_XDG_STANDARD_NEEDS_CLOSE;
           standard_surf_state->isConfigurationNeeded=true;

    };
    surfStandardListener.configure_bounds=[](void *data, struct xdg_toplevel *, int32_t width, int32_t height){
           auto standard_surf_state=static_cast<fi_ref<fi_xdg_standard_surf_state>>(data);
            standard_surf_state->max_width_pos=width;
            standard_surf_state->max_height_pos=height;
    };
    surfStandardListener.wm_capabilities=[](void * data, struct xdg_toplevel *, struct wl_array *capabilities){
            auto standard_surf_state=static_cast<fi_ref<fi_xdg_standard_surf_state>>(data);

            standard_surf_state->capabilities=0;
             for ( uint32_t* curr = (uint32_t*)(capabilities)->data;
     (capabilities)->size != 0 &&
     curr < (uint32_t*)((const char *)(capabilities)->data + (capabilities)->size);
     (curr)++){
        switch (static_cast<xdg_toplevel_wm_capabilities>(*curr)) {

        case XDG_TOPLEVEL_WM_CAPABILITIES_WINDOW_MENU:
                    standard_surf_state->capabilities|=FI_XDG_TOPLEVEL_WM_CAPABILITIES_WINDOW_MENU;
                    break;
        case XDG_TOPLEVEL_WM_CAPABILITIES_MAXIMIZE:
                    standard_surf_state->capabilities|=FI_XDG_TOPLEVEL_WM_CAPABILITIES_MAXIMIZE;
                    break;
        case XDG_TOPLEVEL_WM_CAPABILITIES_FULLSCREEN:
                    standard_surf_state->capabilities|=FI_XDG_TOPLEVEL_WM_CAPABILITIES_FULLSCREEN;
                    break;
        case XDG_TOPLEVEL_WM_CAPABILITIES_MINIMIZE:
                    standard_surf_state->capabilities|=FI_XDG_TOPLEVEL_WM_CAPABILITIES_MINIMIZE;
                    break;
          break;
        }
     }
    };
}

    void configure_xdg_popup_surf_listener(){
        surfPopupListener.configure=[](void *data, struct xdg_popup *, int32_t x, int32_t y, int32_t width, int32_t height){
          auto popup_surf=static_cast<fi_ref<fi_xdg_popup_surface_state>>(data);
          popup_surf->width=width;
          popup_surf->height=height;
          popup_surf->isConfigurationNeeded=1;
          popup_surf->x=x;
          popup_surf->y=y; 
        };
        surfPopupListener.repositioned=[](void *data, struct xdg_popup *, uint32_t) {

        };
        surfPopupListener.popup_done=[](void *data, struct xdg_popup *){
          auto popup_surf=static_cast<fi_ref<fi_xdg_popup_surface_state>>(data);
                popup_surf->isConfigurationNeeded=1;
                popup_surf->needClose=1;
        };
    };
    template<std::derived_from<fi_xdg_surface_state>T>
    void set_xdg_surface(fi_ref<xdg_surface> xdg_surf,fi_ref<T> state){
        xdg_surface_add_listener(xdg_surf,&xsurfListener,(static_cast<fi_ref<fi_xdg_surface_state>>(state)));
    }
    void set_xdg_standard_surf(fi_ref<xdg_toplevel> xdg_standard,fi_ref<fi_xdg_standard_surf_state> state){
        xdg_toplevel_add_listener(xdg_standard,&surfStandardListener,state);
    }
     void set_xdg_popup_surf(fi_ref<xdg_popup> xdg_popup,fi_ref<fi_xdg_popup_surface_state> state){
        xdg_popup_add_listener(xdg_popup,&surfPopupListener,state);
    }
    public:
    fi_xdg_surfaces_listener(){
        configure_xsurf_listener();
        configure_xdg_stabdard_surf_listener();
        configure_xdg_popup_surf_listener();
    }

};
class fi_xdg_shell_manager{
    friend class fi_global_init;
    
    void setXdgShell(xdg_wm_base *shell,uint32_t id){
        xdg_shellData.xdg_shell.reset(shell);
        xdg_shellData.id=id;
    }
    void commit(){
        xdg_wm_base_add_listener(xdg_shellData.xdg_shell.get(),&shell_list,nullptr);
    }
    void remove(uint32_t id){
        if(xdg_shellData.id==id){
            xdg_shellData.xdg_shell.reset(nullptr);
            xdg_shellData.id=id;
        }
    }
    static void on_ping(void*, struct xdg_wm_base* s, uint32_t ser) { xdg_wm_base_pong(s, ser); }
    const struct xdg_wm_base_listener shell_list = { .ping = on_ping };
    
    public:
    fi_xdg_shellData xdg_shellData;
    fi_xdg_surfaces_listener surfListeners;
    
     
};
#endif