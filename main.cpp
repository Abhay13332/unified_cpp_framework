#include <memory>
#include <print>
#include <unistd.h>
#include <wayland-xdg/seatd/eventqueue.hpp>
#include <filesystem>
#include <glsl/texture.hpp>
#include <waylandinterrupt.hpp>
#include <utils/smpointer.hpp>

#include <wayland-client-protocol.h>
// #include <wayland-xdg/fi_pointer_handler.hpp>
#include "compositor_init.hpp"
#include "glsl/font.hpp"
#include "xdg-shell-client-protocol.h"
#include <includeall.hpp>
#include <egl-window/egl-ctx.hpp>
#include <egl-window/egl-surface.hpp>
using namespace std;
 
void err(const string& str){
cout << "err:"<<str;
exit(EXIT_SUCCESS);
}
string readfile(const string &path){
    cout << std::filesystem::absolute(path);
    std:ifstream openfile(path);
    if(!openfile){
        
        err("readfile"+path);

    }
    stringstream buff;
    buff << openfile.rdbuf() ;
    return buff.str();


} 
GLuint createShader(GLenum type,const char* src){
    GLuint sid=glCreateShader(type);
    glShaderSource(sid,1,&src,nullptr);
    glCompileShader(sid);
    GLint isCompiled ;
    glGetShaderiv(sid,GL_COMPILE_STATUS,&isCompiled);
    if(!isCompiled){
          std::array<char,512> buf{}; glGetShaderInfoLog(sid, 512, nullptr, buf.data());
        std::cerr << "GLSL Error: " << buf.data() << "\n";
        err("shaderissue");
    }
   
    return sid;
}
GLuint attachshaderandgetprogram(){
  
    string  frag_src_str=readfile("src_sh/fragment.glsl");
    string  vert_src_str=readfile("src_sh/vertex.glsl");
    const char* vert_src=vert_src_str.c_str();
    const char* frag_src=frag_src_str.c_str();
    const GLuint fragshadId = createShader(GL_FRAGMENT_SHADER,frag_src);
    cout << "fragment compiled" <<"\n";
    const GLuint vertshadId=createShader(GL_VERTEX_SHADER,vert_src);
    cout << "vertex compiled" <<"\n";
    
    GLuint program =glCreateProgram();
    
    glAttachShader(program,vertshadId);
    glAttachShader(program,fragshadId);
    glLinkProgram(program);
    glUseProgram(program);
    glDeleteShader(fragshadId);
    glDeleteShader(vertshadId);
    return program;
    


}
void glUnbindVertexArray(){
    glBindVertexArray(0);
}
int main() {
   
    signals_bind();
    auto ptr= std::make_unique<fi_EventQueue>();
    fi_globals globals(ptr.get());
    fi_disp_reg disp_reg;
    fi_global_init globalsinti(&globals,&disp_reg);
    globalsinti.initglobals();
    // sleep(2);
    // auto *disp= wl_display_connect(nullptr);
    // auto *reg  = wl_display_get_registry(disp);
    // wl_registry_add_listener(reg, &reg_list, nullptr);
    // wl_display_roundtrip(disp);
    //     xdg_wm_base_add_listener(shell.get(), &shell_list, nullptr);
    
    EGLDisplay edpy = eglGetPlatformDisplay(EGL_PLATFORM_WAYLAND_KHR,(EGLNativeDisplayType)disp_reg.disp.get(),nullptr);
    eglInitialize(edpy, nullptr, nullptr);
    const char* eglVersion = eglQueryString(edpy, EGL_VERSION);
    std::cout << "EGL Version: " << eglVersion << std::endl;
    EGLint attr[] = { EGL_RED_SIZE, 8,
         EGL_GREEN_SIZE, 8,
         EGL_BLUE_SIZE, 8, 
         EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
         EGL_SAMPLE_BUFFERS, 1,
        EGL_SAMPLES, 4, 
        EGL_NONE };
        eglBindAPI(EGL_OPENGL_API);
        EGLConfig cfg; EGLint n;
        
        eglChooseConfig(edpy, attr, &cfg, 1, &n);
        
        EGLint cattr[] = { 
            EGL_CONTEXT_MAJOR_VERSION, 4,
            EGL_CONTEXT_MINOR_VERSION,6,
            EGL_CONTEXT_OPENGL_PROFILE_MASK,
            EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
            EGL_NONE 
        };
        EGLContext ctx = eglCreateContext(edpy, cfg, EGL_NO_CONTEXT, cattr);
        
        
        auto *surf = wl_compositor_create_surface(globals.comp_man.wl_compData.wl_comp.get());
        auto *xsurf = xdg_wm_base_get_xdg_surface(globals.xdg_shell_man.xdg_shellData.xdg_shell.get(), surf);
        auto *top = xdg_surface_get_toplevel(xsurf);
        xdg_toplevel_set_title(top, "GPU Animated Window");
        // xdg_surface_add_listener(struct xdg_surface *xdg_surface, const struct xdg_surface_listener *listener, void *data)
        wl_surface_commit(surf);
        // xdg_toplevel_set_max_size(top,400,400);
        auto *surf2 = wl_compositor_create_surface(globals.comp_man.wl_compData.wl_comp.get());
        auto *xsurf2 = xdg_wm_base_get_xdg_surface(globals.xdg_shell_man.xdg_shellData.xdg_shell.get(), surf2);
        auto *top2 = xdg_surface_get_toplevel(xsurf2);
        xdg_toplevel_set_title(top2, "GPU Andfimated Window");
       
        xdg_toplevel_set_parent(top,top2);
       
        // xdg_toplevel_set_fullscreen(top,wl_display_get_);
        int width = 400, height =400;
        struct wl_egl_window *ewin = wl_egl_window_create(surf, width, height);
        EGLSurface esur = eglCreateWindowSurface(edpy, cfg, ewin, nullptr);
        //setting current window for drawing context

        eglMakeCurrent(edpy, esur, esur, ctx);
        GLuint programId=attachshaderandgetprogram();
        // std::print("Ddf",34);
        
 
     GLfloat verts[]={
        -1,-1,    -1,-1,   
         1,1,      1,1,
        -1,1,     -1,1,
         1,-1,     1,-1
    };  
    GLuint indices[]={0,1,2,0,1,3};
    GLuint vbo,vao,ebo;
    glGenVertexArrays(1,&vao);
    
    glGenBuffers(1,&vbo);
    glGenBuffers(1,&ebo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(verts),verts,GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices),indices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,4*(sizeof(GLfloat)),nullptr);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,4*sizeof(GLfloat),reinterpret_cast<void*>(2*sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glUnbindVertexArray();
    GLint time_loc=glGetUniformLocation(programId,"time");
    GLuint pointerX_loc=glGetUniformLocation(programId, "programX");
    GLuint pointerY_loc=glGetUniformLocation(programId, "programY");
    GLint txt1_loc=glGetUniformLocation(programId,"txt1");
    fi_font font("/usr/share/fonts/Adwaita/AdwaitaMono-Regular.ttf");
    font.load_font();
    GLuint txt1Id=fi_glsl_set_texture("/home/abhay/Pictures/Wallpapers/61qbMx4oXJL.jpg").textureId;
    GLint txt2_loc=glGetUniformLocation(programId,"txt2");
    
    // GLuint txt2Id=fi_glsl_set_texture((std::string(SOURCE_DIR)+"new.png")).textureId;
    // cout << txt1Id << " " << txt2Id<<"\n";
    // cout << (font.bitmap.pixels==nullptr) << endl;
     
    cout << font.channels<< endl;
    // stbi_write_png((std::string(SOURCE_DIR)+"new.png").c_str(),font.bitmap.width,font.bitmap.height,3,font.ptr,font.bitmap.width*3);

    // GLuint txtfontbitmapId =fi_glsl_set_texture(font.bitmap.height,font.bitmap.width,font.channels,font.bitmap.pixels).textureId;
    glBindVertexArray(vao);
    float time=0;

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,txt1Id);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D,txt1Id);
    check_glsl_error();
    glUniform1i(txt1_loc,0);
    glUniform1i(txt2_loc,0);
//  fi_font textFont;
//     textFont.load_font();
//     auto piel=textFont.bitmap.pixels;
   float addition=0.01F;
    
   while (!exitflag_sig && wl_display_dispatch(disp_reg.disp.get()) != -1) {
           
            time+=addition;
            //  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            
            glUniform1f(time_loc,time);
            // glUniform1f(pointerX_loc, pointH.x);
            // glUniform1f(pointerY_loc, pointH.y);
            glDrawElements(GL_TRIANGLE_STRIP,6,GL_UNSIGNED_INT,nullptr);
            eglSwapBuffers(edpy, esur);
            if(time>2.1){
               addition=-0.01F;
            }
            if(time<=0){
                addition=0.01F;
            }

       
    }

    
//     eglDestroyContext(edpy, ctx);
//     eglDestroySurface(edpy, surf);
//     eglTerminate(edpy);
   
   
//     return 0;
}