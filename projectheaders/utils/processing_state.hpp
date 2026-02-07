#ifndef PROCESSING_STATE_HPP
#define PROCESSING_STATE_HPP
#include <array>
#include <cstddef>
#include <functional>
#include <includeall.hpp>
#include <magic_enum.hpp>
enum fi_processing_state{
    FI_STATE_NOTINIT=0,
    FI_STATE_CHANGING=1,
    FI_STATE_CHANGED=2,
    FI_STATE_CONFIGURED=3,
    

};

template<typename E>
concept EnumType = std::is_enum_v<E>;
template<typename  E>
constexpr bool isEnum_zero_based(){
    // return ;
    constexpr auto values=magic_enum::enum_values<E>();
    for(int i=0;i<values.size();i++){
        if(magic_enum::enum_integer(values[i])!=i){
            
            return false;
        }
    }

    return true;
}

template<typename E>
concept zeroEnum=std::is_enum_v<E> && isEnum_zero_based<E>();

template <zeroEnum en>
class fi_state_task{
     protected:
     en state;
     std::array<std::function<void()>, magic_enum::enum_count<en>()> lambdas; 
     fi_state_task():state(FI_STATE_NOTINIT){}
     fi_state_task(en state):state(state){}
     fi_state_task(std::array<std::function<void()>, magic_enum::enum_count<en>()> lambdas):lambdas(lambdas){}
     fi_state_task(en state,std::array<std::function<void()>, magic_enum::enum_count<en>()> lambdas):state(state),lambdas(lambdas){}
     virtual ~fi_state_task() = default;
     public:
     virtual void changeState(en newstate)=0;
     virtual void flush()=0;
     
     void addlambdas(int pos,std::function<void()> lambda){
       lambdas[pos]=lambda;
     }

};
class fi_active_task_runner:fi_state_task<fi_processing_state>{
    
    fi_active_task_runner():fi_state_task(FI_STATE_NOTINIT){}
    fi_active_task_runner(fi_processing_state state):fi_state_task(state){}
    fi_active_task_runner(std::array<std::function<void()>, magic_enum::enum_count<fi_processing_state>()> lambdas):fi_state_task(lambdas){}
    fi_active_task_runner(fi_processing_state state,std::array<std::function<void()>, magic_enum::enum_count<fi_processing_state>()> lambdas):fi_state_task(state,lambdas){}
     
    void changeState (fi_processing_state newstate)override{
        state=newstate;
        flush(); 
    }
    private:
    void flush()override{
        lambdas[state]();
    }
};
template<zeroEnum en>
class fi_active_Processor_queue:public fi_state_task<en>{
    std::queue<int> taskQueue{};
    public:
    fi_active_Processor_queue():fi_state_task<en>(0){}
    fi_active_Processor_queue(fi_processing_state state):fi_state_task<en>(state){}
    fi_active_Processor_queue(std::array<std::function<void()>, magic_enum::enum_count<fi_processing_state>()> lambdas):fi_state_task<en>(lambdas){}
    fi_active_Processor_queue(fi_processing_state state,std::array<std::function<void()>, magic_enum::enum_count<fi_processing_state>()> lambdas):fi_state_task<en>(state,lambdas){}
    void changeState(en newstate)override{
        this->state=newstate;
        taskQueue.push(newstate);
         
    } 
    void flush()override{
       while(!taskQueue.empty()){
        this->lambdas[taskQueue.front()]();
        
       }
    }

};

#endif