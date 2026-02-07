#ifndef FI_KEYBOARD_HANDLER_H
#define FI_KEYBOARD_HANDLER_H
#include "utils/smpointer.hpp"
#include "wayland-xdg/seatd/eventqueue.hpp"
#include <includeall.hpp>
#include <xkbcommon/xkbcommon-compat.h>
#include <xkbcommon/xkbcommon.h>
struct fi_xkb_indices {
  xkb_mod_index_t alt, super, caps, shift, ctrl;
} __attribute__((aligned(32)));

struct repeatinfo {};
struct fi_xkb_state_info{
  fi_unique<xkb_state,xkb_state_unref>keystate;
  fi_unique<xkb_keymap,xkb_keymap_unref> kmp;
  fi_unique<xkb_context,xkb_context_unref> ctx;
  fi_xkb_indices indices; 
};
class fi_keyboard_handler {
  friend class fi_seats_manager;
  fi_xkb_state_info xkb_state_info;
  wl_keyboard_listener keyboard_listener;
  fi_ref<fi_EventQueue> queue;
  fi_unique<wl_keyboard, wl_keyboard_release> keyboard;
public:
    fi_keyboard_handler()=delete;

   fi_keyboard_handler(fi_EventQueue *queue);
   void add_keyboard_handler(void (*handler)(void *data, struct wl_keyboard *keyboard,
                                     uint32_t format, int32_t fd,
                                     uint32_t size)){
                keyboard_listener.keymap=handler;
   }
   void add_keyboard_handler(void (*handler)(void *data, struct wl_keyboard *keyboard,
                                  uint32_t serial, uint32_t time, uint32_t key,
                                  uint32_t state)){
                       keyboard_listener.key=handler;             
                                  }
 void add_keyboard_handler(void (*handler)(void *data, wl_keyboard *wl_keyboard,
                                        uint32_t serial,
                                        uint32_t mods_depressed,
                                        uint32_t mods_latched,
                                        uint32_t mods_locked, uint32_t group)){
                       keyboard_listener.modifiers=handler;             
                                  }
 void add_keyboard_handler(void (*handler)(void *data, wl_keyboard *wl_keyboard,
                                    uint32_t serial, wl_surface *surface,
                                    wl_array *keys)){
                       keyboard_listener.enter=handler;             
                                  }                                  
 void add_keyboard_handler(void (*handler)(void *data, wl_keyboard *wl_keyboard,
                                    uint32_t serial, wl_surface *surface)){
                       keyboard_listener.leave=handler;             
                                  }    
  void add_keyboard_handler(void (*handler)(void *data, wl_keyboard *wl_keyboard,
                                          int32_t rate, int32_t delay)){
                       keyboard_listener.repeat_info=handler;             
                                  }                                                            // 
  static void keyboard_handle_keymap(void *data, struct wl_keyboard *keyboard,
                                     uint32_t format, int32_t fd,
                                     uint32_t size);
  static void keyboard_handle_key(void *data, struct wl_keyboard *keyboard,
                                  uint32_t serial, uint32_t time, uint32_t key,
                                  uint32_t state) ;
  void setup() ;
  static void keyboard_handle_modifiers(void *data, wl_keyboard *wl_keyboard,
                                        uint32_t serial,
                                        uint32_t mods_depressed,
                                        uint32_t mods_latched,
                                        uint32_t mods_locked, uint32_t group);
  static void keyboard_handle_enter(void *data, wl_keyboard *wl_keyboard,
                                    uint32_t serial, wl_surface *surface,
                                    wl_array *keys) ;
  static void keyboard_handle_leave(void *data, wl_keyboard *wl_keyboard,
                                    uint32_t serial, wl_surface *surface);
  static void keyboard_handle_repeat_info(void *data, wl_keyboard *wl_keyboard,
                                          int32_t rate, int32_t delay);
};

#endif