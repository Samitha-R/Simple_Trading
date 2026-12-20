#include "MWSRNoOverWriteSlotRingBuffer.h"
#include <thread>

void addData(MWSRNoOverWriteSlotRingBuffer<int>& buffer, std::atomic<int>& count)
{
    for (auto i = 0; i < 131072; ++i) {
        auto slot = buffer.getWriteSlot();

        if (!slot)
            continue;
        
        slot->getData() = i;

        buffer.setWriteComplete(slot);
    }
    count.fetch_add(1, std::memory_order_acq_rel);
}

int main()
{
    std::atomic<int> count;
    count.store(0, std::memory_order_release);
    MWSRNoOverWriteSlotRingBuffer<int> buffer(131072);
    long long sum = 0;
    int dataCount = 0;
    std::jthread t1(addData, std::ref(buffer), std::ref(count));
    std::jthread t2(addData, std::ref(buffer), std::ref(count));

    while (true) {

        auto slot = buffer.getReadSlot();

        if (!slot) {

            if (count.load(std::memory_order_acquire) == 2)
                break;

            continue;
        }
        sum += slot->getData();
        ++dataCount;
        buffer.setReadComplete(slot);
    }
    
    if (dataCount != 262144 || sum != 17179738112)
        return 1;

    return 0;
}