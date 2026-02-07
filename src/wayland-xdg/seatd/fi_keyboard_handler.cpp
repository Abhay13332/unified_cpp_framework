#include <wayland-xdg/seatd/fi_keyboard_handler.hpp>

fi_keyboard_handler::fi_keyboard_handler(fi_EventQueue *queue) : queue(queue){
     keyboard_listener.key = keyboard_handle_key;
    keyboard_listener.keymap = keyboard_handle_keymap;
    keyboard_listener.modifiers = keyboard_handle_modifiers;
    keyboard_listener.enter = keyboard_handle_enter;
    keyboard_listener.leave = keyboard_handle_leave;
    keyboard_listener.repeat_info = keyboard_handle_repeat_info;
}
void fi_keyboard_handler::keyboard_handle_keymap(void *data, struct wl_keyboard *keyboard,
                                     uint32_t format, int32_t fd,
                                     uint32_t size) {
    auto *instance = static_cast<fi_keyboard_handler *>(data);
    instance->xkb_state_info.ctx.reset(xkb_context_new(XKB_CONTEXT_NO_FLAGS));
    char *memmap =
        static_cast<char *>(mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0));
    instance->xkb_state_info.kmp.reset(xkb_keymap_new_from_string(
        instance->xkb_state_info.ctx.get(), memmap, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS));
    munmap(reinterpret_cast<void *>(mmap), size);
    close(fd);

    // setting indices
    instance->xkb_state_info.indices.alt = xkb_keymap_mod_get_index(instance->xkb_state_info.kmp.get(), XKB_MOD_NAME_ALT);
    instance->xkb_state_info.indices.caps = xkb_keymap_mod_get_index(instance->xkb_state_info.kmp.get(), XKB_MOD_NAME_CAPS);
    instance->xkb_state_info.indices.ctrl = xkb_keymap_mod_get_index(instance->xkb_state_info.kmp.get(), XKB_MOD_NAME_CTRL);
    instance->xkb_state_info.indices.shift = xkb_keymap_mod_get_index(instance->xkb_state_info.kmp.get(), XKB_MOD_NAME_SHIFT);
    instance->xkb_state_info.indices.super = xkb_keymap_mod_get_index(instance->xkb_state_info.kmp.get(), XKB_MOD_NAME_LOGO);

    // setting keystate for instance
    instance->xkb_state_info.keystate.reset(xkb_state_new(instance->xkb_state_info.kmp.get()));
  }
void fi_keyboard_handler::keyboard_handle_key(void *data, struct wl_keyboard *keyboard,
                                  uint32_t serial, uint32_t time, uint32_t key,
                                  uint32_t state) {
    auto* instance_ref = static_cast<fi_keyboard_handler *>(data);

    uint32_t xkbkey = 8 + key;
    if (state == WL_KEYBOARD_KEY_STATE_PRESSED ||
        state == WL_KEYBOARD_KEY_STATE_RELEASED) {
      char buf[128];
      
      auto sym=xkb_state_key_get_one_sym(instance_ref->xkb_state_info.keystate.get(),xkbkey);
      xkb_keysym_get_name(sym,buf, sizeof(buf));
      std::cout << buf<< std::endl;

      fi_event keyboard_event = {
          .eventtype = state == WL_KEYBOARD_KEY_STATE_PRESSED
                           ? FI_KEYBOARD_PRESSED
                           : FI_KEYBOARD_RELEASED,

      };
      keyboard_event.Data =
          std::make_unique<fi_event_keyboard_data>((fi_event_keyboard_data{
              .keypressed = std::string(buf),
              .modifier_states{
                  .alt = (bool)xkb_state_mod_index_is_active(
                      instance_ref->xkb_state_info.keystate.get(), instance_ref->xkb_state_info.indices.alt,
                      XKB_STATE_MODS_EFFECTIVE),
                  .ctrl = (bool)xkb_state_mod_index_is_active(
                      instance_ref->xkb_state_info.keystate.get(), instance_ref->xkb_state_info.indices.ctrl,
                      XKB_STATE_MODS_EFFECTIVE),
                  .shift = (bool)xkb_state_mod_index_is_active(
                      instance_ref->xkb_state_info.keystate.get(), instance_ref->xkb_state_info.indices.shift,
                      XKB_STATE_MODS_EFFECTIVE),
                  .super = (bool)xkb_state_mod_index_is_active(
                      instance_ref->xkb_state_info.keystate.get(), instance_ref->xkb_state_info.indices.super,
                      XKB_STATE_MODS_EFFECTIVE),
                  .caps_lock = (bool)xkb_state_mod_index_is_active(
                      instance_ref->xkb_state_info.keystate.get(), instance_ref->xkb_state_info.indices.caps,
                      XKB_STATE_MODS_EFFECTIVE),

              }}));
              if((bool)xkb_state_mod_index_is_active(
                      instance_ref->xkb_state_info.keystate.get(), instance_ref->xkb_state_info.indices.ctrl,
                      XKB_STATE_MODS_EFFECTIVE) && std::string(buf)=="c" ){
                        std::exit(3);
                        std::cout << "yes" << std::endl; 
                      }else{
                        std::cout << "no" << std::endl; 
                      }

      instance_ref->queue->addEvent(std::move(keyboard_event));
    }
  }
  void fi_keyboard_handler::setup() {
   
    // remain
    if(keyboard.get()==nullptr){
        exit(2);
    }
    wl_keyboard_add_listener(keyboard.get(), &keyboard_listener, this);
  }
 void fi_keyboard_handler::keyboard_handle_modifiers(void *data, wl_keyboard *wl_keyboard,
                                        uint32_t serial,
                                        uint32_t mods_depressed,
                                        uint32_t mods_latched,
                                        uint32_t mods_locked, uint32_t group) {
    xkb_state_update_mask(static_cast<fi_keyboard_handler*>(data)->xkb_state_info.keystate.get(), mods_depressed,mods_latched, mods_locked, 0,0,group);
  }
 void fi_keyboard_handler::keyboard_handle_enter(void *data, wl_keyboard *wl_keyboard,
                                    uint32_t serial, wl_surface *surface,
                                    wl_array *keys) {}
 void fi_keyboard_handler::keyboard_handle_leave(void *data, wl_keyboard *wl_keyboard,
                                    uint32_t serial, wl_surface *surface) {}
 void fi_keyboard_handler::keyboard_handle_repeat_info(void *data, wl_keyboard *wl_keyboard,
                                          int32_t rate, int32_t delay) {}

