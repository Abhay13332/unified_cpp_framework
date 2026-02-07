#ifndef EGL_SURFACE_HPP
#define EGL_SURFACE_HPP
#include <includeall.hpp>
#include <compositor_init.hpp>
#include <wayland-xdg/wayland-globals/fi_xdg_handler.hpp>
#include <utils/smpointer.hpp>
#include <utils/processing_state.hpp>
struct fi_wayland_surf_state{
    int32_t scale;
    int32_t transform;
    fi_ref<wl_output> wl_out;
    fi_processing_state processState;

};
class fi_wl_surface_listener{
    // friend class fi_wayland_surface;
    wl_surface_listener wlSurfListener={};
    fi_wl_surface_listener(){
        setDefaultListener();
    } 
    void setDefaultListener(){
        wlSurfListener.enter=[](void *data, struct wl_surface *, struct wl_output *wl_out){
            auto fi_wayland_surf_inst=static_cast<fi_ref<fi_wayland_surf_state>>(data);
            fi_wayland_surf_inst->wl_out=wl_out;
            fi_wayland_surf_inst->processState=FI_STATE_CHANGING;
            
        };
        wlSurfListener.leave=[](void *data, struct wl_surface *, struct wl_output *){
            auto fi_wayland_surf_inst=static_cast<fi_ref<fi_wayland_surf_state>>(data);
            fi_wayland_surf_inst->wl_out=nullptr;
            fi_wayland_surf_inst->processState=FI_STATE_CHANGING;

        };
        wlSurfListener.preferred_buffer_scale=[](void *data, struct wl_surface *, int32_t scale) {
            auto fi_wayland_surf_inst=static_cast<fi_ref<fi_wayland_surf_state>>(data);
                fi_wayland_surf_inst->scale=scale;
        };
        wlSurfListener.preferred_buffer_transform=[](void *data, struct wl_surface *, uint32_t transform){
            auto fi_wayland_surf_inst=static_cast<fi_ref<fi_wayland_surf_state>>(data);
                fi_wayland_surf_inst->transform=transform;

        };
    }
    public:
    void setListener(fi_ref<wl_surface> wl_surf,fi_ref<fi_wayland_surf_state> state){
        wl_surface_add_listener(wl_surf, &wlSurfListener, state);
    }
};

class fi_wayland_surface{
    protected:
    fi_wayland_surface()=delete;
    
    fi_unique<wl_surface,wl_surface_destroy> wl_surface;
    fi_ref<wl_output> output;
    fi_wayland_surf_state wlSurfState;
    static fi_wl_surface_listener wlSurfListenerSetter;
    fi_wayland_surface(fi_globals& globals){
        wl_surface.reset(wl_compositor_create_surface(globals.comp_man.wl_compData.wl_comp.get()));
        wlSurfListenerSetter.setListener(wl_surface.get(),&wlSurfState);
    }
    public:
    void commit(){
        wl_surface_commit(wl_surface.get());
    }
    
};

class fi_xdg_surface:public fi_wayland_surface{
    friend class fi_layer_surface_builder;
    
    protected:
    fi_unique<xdg_surface, xdg_surface_destroy> xdg_surf;
    fi_xdg_surface()=delete;
    fi_xdg_surface(fi_globals& globals):fi_wayland_surface(globals){
        xdg_surf.reset(xdg_wm_base_get_xdg_surface(globals.xdg_shell_man.xdg_shellData.xdg_shell.get(), wl_surface.get())); 

    } 
};





class fi_xdg_standard_surface:fi_xdg_surface{
    friend class fi_xdg_standard_surface_builder;
    fi_unique<xdg_toplevel, xdg_toplevel_destroy> top_surf;
     

    fi_xdg_standard_surf_state taskedState;
    fi_xdg_standard_surface()=delete;
    fi_xdg_standard_surface(fi_globals& globals,fi_xdg_standard_surf_state state):fi_xdg_surface(globals),taskedState(state){
     top_surf.reset(xdg_surface_get_toplevel(xdg_surf.get()));       
     globals.xdg_shell_man.surfListeners.set_xdg_surface<fi_xdg_standard_surf_state>(xdg_surf.get(), &taskedState);
     globals.xdg_shell_man.surfListeners.set_xdg_standard_surf(top_surf.get(), &taskedState);
        
    
    }
 
    public:
     fi_xdg_standard_surface& set_max_size(int width,int height){
        xdg_toplevel_set_max_size(top_surf.get(),  width, height);
        return *this;
    }
    fi_xdg_standard_surface& set_min_size(int width,int height){
        xdg_toplevel_set_min_size( top_surf.get(),width, height);
        return *this;
    }
     fi_xdg_standard_surface& set_title(std::string title){
        xdg_toplevel_set_title(top_surf.get(),std::move(title.c_str()));
        
        return *this;
    }
    
    
    
    
    
   



};
class fi_xdg_standard_surface_builder{
    fi_xdg_standard_surf_state taskedState{};
    int maxHeight=-1,maxWidth=-1,minHeight=-1,minWidth=-1;
    std::string title;
    fi_xdg_standard_surface_builder& set_title(std::string title){
        this->title=title;
        return *this;
    }
    fi_xdg_standard_surface_builder& req_width(int width){
        taskedState.width=width;
        return *this;
    }
    fi_xdg_standard_surface_builder& set_max_width(int width){
        maxWidth=width;
        return *this;
    }
    fi_xdg_standard_surface_builder& set_min_width(int width){
        minWidth=width;
        return *this;
    }
    fi_xdg_standard_surface_builder& req_height(int height){
        taskedState.height=height;
        return *this;
    }
    fi_xdg_standard_surface_builder& set_max_height(int height){
        maxHeight=height;
        return *this;
    }
    fi_xdg_standard_surface_builder& set_min_height(int height){
        minHeight=height;
        return *this;
    }
    fi_xdg_standard_surface build(fi_globals& globals){
        fi_xdg_standard_surface standard_surf(globals,taskedState);
        if(maxHeight!=-1 &&maxWidth!=-1){

            standard_surf.set_max_size(maxWidth,  maxHeight);
        }
        if(minHeight!=-1 && minWidth!=-1){
            standard_surf.set_min_size(minWidth,minHeight);
        }
        standard_surf.commit();

        return standard_surf;
    }
    
  


};
class fi_xdg_popup_surface:fi_xdg_surface{
    fi_unique<xdg_popup, xdg_popup_destroy> pop_surf;
    fi_xdg_popup_surface_state taskedState;
    fi_xdg_popup_surface(fi_globals& globals,fi_xdg_standard_surface& parent):fi_xdg_surface(globals){
            
    }
};

enum FI_LAYER_SURFACE_POSITION {
    TOP=ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT|ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT|ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP,
    RIGHT=ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT|ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP|ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM,
    LEFT=ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT|ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP|ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM,
    BOTTOM=ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT|ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT|ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM,
    FULLSCREEN=ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT|ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT|ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP|ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM,
    CENTER=0

};

enum FI_LAYER_Z_INDEX{
    BACKGROUND=ZWLR_LAYER_SHELL_V1_LAYER_BACKGROUND,
    Z_BOTTOM=ZWLR_LAYER_SHELL_V1_LAYER_BOTTOM,
    Z_TOP=ZWLR_LAYER_SHELL_V1_LAYER_TOP,
    Z_OVERLAY=ZWLR_LAYER_SHELL_V1_LAYER_OVERLAY
};
namespace FI_LAYER_TYPE{
    constexpr std::string PANEL="panel";
    constexpr std::string BACKGROUND="background";
    constexpr std::string LAUNCHER="launcher";
    constexpr std::string NOTIFICATIONS="notifications";
    constexpr std::string LOCKSCREEN="lockscreen";



};
struct FI_LAYER_SURFACE_MARGIN{
    int top=0;
    int bottom=0;
    int right=0;
    int left=0;
};

struct layer_init_settings {
   int height=0;
   int width=0;
   FI_LAYER_SURFACE_MARGIN margin;
   FI_LAYER_SURFACE_POSITION anchors;
   int exclusionZone=0;
   int keyboardInteractable=0;
   FI_LAYER_Z_INDEX zIndex=FI_LAYER_Z_INDEX::Z_TOP;
   std::string NAME=FI_LAYER_TYPE::PANEL;   
};
class fi_layer_surface:fi_wayland_surface{
    friend class fi_layer_surface_builder;
    fi_unique<zwlr_layer_surface_v1,zwlr_layer_surface_v1_destroy> layer_surf;
    layer_init_settings currSettings;
    fi_layer_surface()=delete;
    
    fi_layer_surface(fi_globals &globals,layer_init_settings initSettings,wl_egl_window* ewin):fi_wayland_surface(globals),currSettings(initSettings){
        layer_surf.reset(zwlr_layer_shell_v1_get_layer_surface(globals.wlr_layer_man.wlr_layerData.wlr_layer_shell.get(),
        wl_surface.get(),NULL,initSettings.zIndex,initSettings.NAME.c_str())); 
        std::tuple<int &, int &,wl_egl_window*>  tupleData(currSettings.width,currSettings.height,ewin);
        globals.wlr_layer_man.configure_layer(layer_surf.get(), &tupleData);
        zwlr_layer_surface_v1_set_size(layer_surf.get(),initSettings.width,initSettings.height);
        zwlr_layer_surface_v1_set_anchor(layer_surf.get(),initSettings.anchors);
        zwlr_layer_surface_v1_set_margin(layer_surf.get(),initSettings.margin.top,initSettings.margin.right,initSettings.margin.bottom,initSettings.margin.left);
        int exclusionZone=0;
        if(initSettings.exclusionZone==0){
            switch (initSettings.anchors) {
                case TOP:
                case BOTTOM:
                     exclusionZone=initSettings.height;
                     break;
                case RIGHT:
                case LEFT:
                     exclusionZone=initSettings.width;
                case CENTER:
                case FULLSCREEN:
                     exclusionZone=0;
                     break;
                }
        }else if(initSettings.exclusionZone!=-1){
            exclusionZone=initSettings.exclusionZone;
        }
        zwlr_layer_surface_v1_set_exclusive_zone(layer_surf.get(),exclusionZone);
        zwlr_layer_surface_v1_set_keyboard_interactivity(layer_surf.get(), initSettings.keyboardInteractable);
        commit();
    }
    public:
    fi_layer_surface& window_height(int height){
            currSettings.height=height;
            zwlr_layer_surface_v1_set_size(layer_surf.get(),currSettings.width,currSettings.height);
            
            return *this;
    }
    fi_layer_surface& window_width(int width){
        currSettings.width=width;
        zwlr_layer_surface_v1_set_size(layer_surf.get(),currSettings.width,currSettings.height);
        
        return *this;
    }
    fi_layer_surface& window_attach(FI_LAYER_SURFACE_POSITION pos){
        currSettings.anchors=pos;
        zwlr_layer_surface_v1_set_anchor(layer_surf.get(),currSettings.anchors);

        return *this;
    }
    fi_layer_surface& window_margin_left(int margin){
        currSettings.margin.left=margin;
        zwlr_layer_surface_v1_set_margin(layer_surf.get(),currSettings.margin.top,currSettings.margin.right,currSettings.margin.bottom,currSettings.margin.left);
        
        return *this;
    }
    fi_layer_surface& window_margin_right(int margin){
        currSettings.margin.right=margin;
        zwlr_layer_surface_v1_set_margin(layer_surf.get(),currSettings.margin.top,currSettings.margin.right,currSettings.margin.bottom,currSettings.margin.left);

        return *this;
    }
    fi_layer_surface& window_margin_top(int margin){
        currSettings.margin.top=margin;
        zwlr_layer_surface_v1_set_margin(layer_surf.get(),currSettings.margin.top,currSettings.margin.right,currSettings.margin.bottom,currSettings.margin.left);

        return *this;
    }
    fi_layer_surface& window_margin_bottom(int margin){
        currSettings.margin.bottom=margin;
        zwlr_layer_surface_v1_set_margin(layer_surf.get(),currSettings.margin.top,currSettings.margin.right,currSettings.margin.bottom,currSettings.margin.left);
       ;

        return *this;
    }
    fi_layer_surface& enable_exclusive_zone(int value=0){
         currSettings.exclusionZone=value;
         zwlr_layer_surface_v1_set_margin(layer_surf.get(),currSettings.margin.top,currSettings.margin.right,currSettings.margin.bottom,currSettings.margin.left);
        
         return  *this;    
    }
    fi_layer_surface& disable_exclusion_zone(){
        currSettings.exclusionZone=-1;
        int exclusionZone=0;
        if(currSettings.exclusionZone==0){
            switch (currSettings.anchors) {
                case TOP:
                case BOTTOM:
                     exclusionZone=currSettings.height;
                     break;
                case RIGHT:
                case LEFT:
                     exclusionZone=currSettings.width;
                case CENTER:
                case FULLSCREEN:
                     exclusionZone=0;
                     break;
                }
        }else if(currSettings.exclusionZone!=-1){
            exclusionZone=currSettings.exclusionZone;
        }
        zwlr_layer_surface_v1_set_exclusive_zone(layer_surf.get(),exclusionZone);
        return *this;
    }
    fi_layer_surface& enable_keyboard(){
        currSettings.keyboardInteractable=1;
        zwlr_layer_surface_v1_set_keyboard_interactivity(layer_surf.get(), currSettings.keyboardInteractable);
        return *this;
    }
    fi_layer_surface& layer_position(FI_LAYER_Z_INDEX zIndex){
        currSettings.zIndex=zIndex;
        zwlr_layer_surface_v1_set_layer(layer_surf.get(),currSettings.zIndex);
        return *this;
    }
    

    
};
class fi_layer_surface_builder{
    layer_init_settings initSettings;
    public:

    fi_layer_surface_builder& window_height(int height){
            initSettings.height=height;
            return *this;
    }
    fi_layer_surface_builder& window_width(int width){
        initSettings.width=width;
        return *this;
    }
    fi_layer_surface_builder& window_attach(FI_LAYER_SURFACE_POSITION pos){
        initSettings.anchors=pos;
        return *this;
    }
    fi_layer_surface_builder& window_margin_left(int margin){
        initSettings.margin.left=margin;
        return *this;
    }
    fi_layer_surface_builder& window_margin_right(int margin){
        initSettings.margin.right=margin;
        return *this;
    }
    fi_layer_surface_builder& window_margin_top(int margin){
        initSettings.margin.top=margin;
        return *this;
    }
    fi_layer_surface_builder& window_margin_bottom(int margin){
        initSettings.margin.bottom=margin;
        return *this;
    }
    fi_layer_surface_builder& enable_exclusive_zone(int value=0){
         initSettings.exclusionZone=value;
        return  *this;    
    }
    fi_layer_surface_builder& disable_exclusion_zone(){
        initSettings.exclusionZone=-1;
        return *this;
    }
    fi_layer_surface_builder& enable_keyboard(){
        initSettings.keyboardInteractable=1;
        return *this;
    }
    fi_layer_surface_builder& layer_position(FI_LAYER_Z_INDEX zIndex){
        initSettings.zIndex=zIndex;
        return *this;
    }
    fi_layer_surface build(fi_globals& globals,wl_egl_window* ewin){
        return fi_layer_surface(globals,initSettings,ewin);
       
    }





};
#endif