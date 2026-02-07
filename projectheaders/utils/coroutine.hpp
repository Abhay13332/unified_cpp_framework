#ifndef COROUTINE_HPP
#define COROUTINE_HPP
#include "utils/processing_state.hpp"
#include <coroutine>
#include <includeall.hpp>
#include <type_traits>
#include <absl/hash/hash.h>
namespace fi_coro{
template <typename T>
concept TaskSuspension=std::is_same_v<T, std::suspend_always> || std::is_same_v<T, std::suspend_never>;
template<TaskSuspension init=std::suspend_always,TaskSuspension fin=std::suspend_never>
struct task{
    
    struct promise_type{
       
        std::coroutine_handle<> waiter{};
        
        task get_return_object(){
            return task{std::coroutine_handle<promise_type>::from_promise(*this)};
        };
        init initial_suspend() { return {}; } // Start suspended
        fin final_suspend() noexcept { return {}; }
        void unhandled_exception() { std::terminate(); }
        void return_void(){

        }

    };
    ///absl::flat_hash_mapabsl
    task(const task&)=delete;
    task& operator=(const task& )=delete;
    ~task(){if(handle) handle.destroy();}
    std::coroutine_handle<promise_type> handle;
    task(std::coroutine_handle<promise_type> handle ):handle(handle){}
    task(task&& other) noexcept : handle(other.handle) {
        other.handle = nullptr;  
    }




};

template<zeroEnum en,TaskSuspension init=std::suspend_always,TaskSuspension fin=std::suspend_never>
struct async_state_runner{
    
    public:
    bool await_ready(std::coroutine_handle<typename task<init,fin>::promise_type> handle)const noexcept{
        
    }
    void await_suspend(std::coroutine_handle<> h){

    };
    void await_resume() const noexcept {

    }

    
};
struct async_state_manager{
    
};

}


#endif