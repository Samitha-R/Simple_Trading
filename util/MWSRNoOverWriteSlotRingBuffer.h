#ifndef MWSR_NO_OVERWRITE_RING_BUFFER_H
#define MWSR_NO_OVERWRITE_RING_BUFFER_H

#include <memory>
#include <atomic>
#include <vector>
#include "CommonUtils.h"

template<typename T> class MWSRNoOverWriteSlotRingBuffer
{
    
public:
    struct Slot {
    friend class MWSRNoOverWriteSlotRingBuffer<T>;
    public:
        Slot() { }
        Slot(const T& data) : data_(data) {}
        Slot(const Slot& t) : data_(t.data_) {}
        ~Slot() {}
    public:
        T& getData() { return data_; }
    private:
        T data_;
        std::atomic<std::size_t> seq_ = 0;
    };

public:
    MWSRNoOverWriteSlotRingBuffer(std::size_t size);
    MWSRNoOverWriteSlotRingBuffer(std::size_t size, const T& t);

public:
    Slot* getWriteSlot();
    Slot* getReadSlot();
    void setWriteComplete(Slot *t);
    void setReadComplete(Slot *t);

private:
   std::size_t size_;
   std::size_t mask_;
   std::atomic<std::size_t> writeIndex_ = {0 };
   std::size_t readIndex_  = { 0 };
   std::vector<Slot> array_;
};

 template<typename T> MWSRNoOverWriteSlotRingBuffer<T>::MWSRNoOverWriteSlotRingBuffer(std::size_t size) : size_(size),  mask_(size - 1),array_(size)
 {
    if (size_ < 2 || !isPowerOfTwo(size)) {
        throw std::invalid_argument("Size ahould be power of two");
    }

    for (std::size_t i = 0; i < size_; ++i) {
        array_[i].seq_.store(i, std::memory_order_release);
    }
 }

template<typename T> MWSRNoOverWriteSlotRingBuffer<T>::MWSRNoOverWriteSlotRingBuffer(std::size_t size, const T& t) : size_(size),  mask_(size - 1), array_(size, Slot(t))
{ 
    if (size_ < 2 || !isPowerOfTwo(size)) {
        throw std::invalid_argument("Size ahould be power of two");
    }
    
    for (std::size_t i = 0; i < size_; ++i) {
         array_[i].seq_.store(i, std::memory_order_release);
    }
}

template<typename T> MWSRNoOverWriteSlotRingBuffer<T>::Slot* MWSRNoOverWriteSlotRingBuffer<T>::getWriteSlot()
{
    while(true) 
    {
        auto wi = writeIndex_.load(std::memory_order_acquire);
        auto& slot = array_[wi & mask_];
        auto seq = slot.seq_.load(std::memory_order_acquire);

        if (seq == wi) {

            if (writeIndex_.compare_exchange_strong(wi, wi + 1, std::memory_order_acq_rel)) {
                return &slot;
            }

        } else if (seq < wi) {
            return nullptr;
        } 

    }
}

template<typename T> void MWSRNoOverWriteSlotRingBuffer<T>::setWriteComplete(Slot *t)
{
    auto val = t->seq_.load(std::memory_order_relaxed);
    t->seq_.store(val + 1, std::memory_order_release);
}

template<typename T> MWSRNoOverWriteSlotRingBuffer<T>::Slot* MWSRNoOverWriteSlotRingBuffer<T>::getReadSlot()
{
    auto &slot = array_[readIndex_ & mask_];
    auto seq = slot.seq_.load(std::memory_order_acquire);

    if (seq != readIndex_ + 1)
        return nullptr;
        
    ++readIndex_;
    return &slot;
}

template<typename T> void MWSRNoOverWriteSlotRingBuffer<T>::setReadComplete(Slot *t)
{
    auto val = t->seq_.load(std::memory_order_relaxed);
    t->seq_.store(val - 1 + size_, std::memory_order_release);
}

#endif