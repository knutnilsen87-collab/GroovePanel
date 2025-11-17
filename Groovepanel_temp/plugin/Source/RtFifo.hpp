#pragma once


#include <atomic>


#include <cstddef>


template<typename T, size_t N>


class RtFifo {


public:


    RtFifo(): head_(0), tail_(0) {}


    bool push(const T& v){


        auto h = head_.load(std::memory_order_relaxed);


        auto nh = (h + 1) % N;


        if(nh == tail_.load(std::memory_order_acquire)) return false;


        buf_[h] = v;


        head_.store(nh, std::memory_order_release);


        return true;


    }


    bool pop(T& out){


        auto t = tail_.load(std::memory_order_relaxed);


        if(t == head_.load(std::memory_order_acquire)) return false;


        out = buf_[t];


        tail_.store((t + 1) % N, std::memory_order_release);


        return true;


    }


    bool empty() const { return head_.load(std::memory_order_acquire)==tail_.load(std::memory_order_acquire); }


private:


    T buf_[N];


    std::atomic<size_t> head_, tail_;


};





