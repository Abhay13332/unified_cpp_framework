#ifndef FI_SEAT_HANDLER_HPP
#define FI_SEAT_HANDLER_HPP
#include <cstdint>
#include <includeall.hpp>
#include "wayland-xdg/seatd/eventqueue.hpp"
#include "wayland-xdg/seatd/fi_keyboard_handler.hpp"
#include "wayland-xdg/seatd/fi_pointer_handler.hpp"
#include "wayland-xdg/seatd/fi_touch_handler.hpp"
#include <utils/smpointer.hpp>
#include <wayland-client-protocol.h>
struct fi_seatData{
    uint32_t id{}; 
    std::string name;
    fi_unique<wl_seat, wl_seat_release> seat;
    fi_keyboard_handler keyboard_man;
    fi_pointer_handler pointer_man;
    fi_touch_handler touch_man;
    fi_seatData()=delete;
    fi_seatData(fi_ref<fi_EventQueue> queue):keyboard_man(queue),pointer_man(queue),touch_man(queue){};
    
    
} __attribute__((aligned(64))) ;
class fi_seats_manager{
     friend class fi_global_init;
     fi_seatData currentSeat;
     fi_ref<fi_EventQueue> queue;
     
     wl_seat_listener seat_listener{};
     void setupDefaultListener();
      
     void removeSeat(uint32_t id){
       for(int i=0;i<seatd.size();i++){
         if(seatd[i].id==id){
           seatd.erase(seatd.begin()+i);
           break;
           
          }
        }
      }
      void removeSeat(fi_ref<wl_seat> seat){
        for(int i=0;i<seatd.size();i++){
         if(seatd[i].seat.get()==seat){
           seatd.erase(seatd.begin()+i);
           break;
           
          }
        }
      }
      void commitSeat(){
        wl_seat_add_listener(currentSeat.seat.get(),&seat_listener,&currentSeat);
        seatd.emplace_back(std::move(currentSeat));
        currentSeat=fi_seatData(queue);      
      }
      void setCurrSeat(wl_seat* seat,uint32_t id){
        currentSeat.id=id;
        currentSeat.seat.reset(seat);
        
      }
      
      public:
      fi_seats_manager()=delete;
      fi_seats_manager(fi_ref<fi_EventQueue> queue):queue(queue),currentSeat(queue){
        setupDefaultListener();
      };
      std::vector<fi_seatData> seatd{};
      
      
      void set_listener(void (*handler)(void *data, struct wl_seat *curr_seat, uint32_t caps));
      void set_listener(void (*handler)(void * data, struct wl_seat * curr_seat, const char * name));
   


    
};
#endif