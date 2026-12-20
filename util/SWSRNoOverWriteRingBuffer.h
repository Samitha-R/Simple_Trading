#ifndef SWSR_NO_OVER_WRITE_RING_BUFFER_H
#define SWSR_NO_OVER_WRITE_RING_BUFFER_H

#include <memory>
#include <atomic>
#include <vector>
#include "CommonUtils.h"

template<typename T> class SWSRNoOverWriteRingBuffer {
public:
    SWSRNoOverWriteRingBuffer(std::size_t size);
    bool write(const T &data);
    bool read(T &data);
    bool empty();


private:
    std::size_t mask_;
    std::vector<T> array_;
    std::atomic<std::size_t> writeEnd_ = 0;
    std::atomic<std::size_t> readEnd_ = 0;
};

template<typename T> SWSRNoOverWriteRingBuffer<T>::SWSRNoOverWriteRingBuffer(std::size_t size) : mask_(size - 1), array_(size)
{
    if (size == 0 || !isPowerOfTwo(size)) {
        throw std::invalid_argument("Size must be greater than zero.");
    }
}

template<typename T> bool SWSRNoOverWriteRingBuffer<T>::write(const T &data)
{
    auto writeEndT = writeEnd_.load(std::memory_order_acquire);

    if ((writeEndT - readEnd_.load(std::memory_order_acquire)) == array_.size())
        return false;

    array_[writeEndT & mask_] = data;
    writeEnd_.store(writeEndT + 1, std::memory_order_release);
    return true;
}

template<typename T> bool SWSRNoOverWriteRingBuffer<T>::read(T &data)
{
    auto readEndT = readEnd_.load(std::memory_order_acquire);

    if (writeEnd_.load(std::memory_order_acquire) == readEndT)
        return false;

    data = array_[readEndT & mask_];
    readEnd_.store(readEndT + 1, std::memory_order_release);
    return true;
}

template<typename T> bool SWSRNoOverWriteRingBuffer<T>::empty()
{
    
    return writeEnd_.load(std::memory_order_acquire) == readEnd_.load(std::memory_order_acquire);

}

#endif