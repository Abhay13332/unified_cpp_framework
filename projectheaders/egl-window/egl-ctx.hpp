#ifndef EGL_CTX_HPP
#define EGL_CTX_HPP
#include <EGL/egl.h>
#include <functional>
#include <utils/smpointer.hpp>
// #include <includeall.hpp>
#include "egl-window.hpp"
class fi_egl_ctx{
    friend class fi_egl_ctx_shared;
    protected:
    // public:
    fi_egl_configuration& egl_cfg;
    fi_egl_display edpy;
    EGLContext ctx{};

    fi_egl_ctx(fi_egl_configuration& egl_cfg,fi_egl_display edpy):egl_cfg(egl_cfg),edpy(edpy){}
    void createCtx(const std::function<int(std::vector<EGLConfig>&)>& get_best_cfg=([](std::vector<EGLConfig>& ){return 0;})){
        ctx=eglCreateContext(edpy.edpy,egl_cfg.cfg[get_best_cfg(egl_cfg.cfg)], EGL_NO_CONTEXT, egl_cfg.ctxattr);

    }



};
class fi_egl_ctx_shared:fi_egl_ctx{
    fi_ref<fi_egl_ctx> baseCtx;
    fi_egl_ctx_shared(fi_egl_configuration& egl_cfg,fi_egl_display edpy):fi_egl_ctx(egl_cfg, edpy),baseCtx(nullptr){}
    fi_egl_ctx_shared(fi_egl_ctx baseCtx):fi_egl_ctx(baseCtx.egl_cfg,baseCtx.edpy){
        this->baseCtx=&baseCtx;

    }
     void createCtx(fi_egl_ctx baseCtx,const std::function<int(std::vector<EGLConfig>&)>& get_best_cfg=([](std::vector<EGLConfig>& ){return 0;})){
        this->baseCtx=&baseCtx;
        ctx=eglCreateContext(edpy.edpy,egl_cfg.cfg[get_best_cfg(egl_cfg.cfg)], baseCtx.ctx, egl_cfg.ctxattr);

    }
    void createCtx(const std::function<int(std::vector<EGLConfig>&)>& get_best_cfg=([](std::vector<EGLConfig>& ){return 0;})){
        if(baseCtx==nullptr){
            std::cout << "baseCtx not set " << std::endl; 
            exit(3);
        }
        ctx=eglCreateContext(edpy.edpy,egl_cfg.cfg[get_best_cfg(egl_cfg.cfg)], baseCtx->ctx, egl_cfg.ctxattr);

    }

};
#endif