#include "SWSRNoOverWriteRingBuffer.h"
#include <thread>

void addData(SWSRNoOverWriteRingBuffer<int>& buffer, std::atomic<int>& count)
{
    for (auto i = 0; i < 131072; ++i) {

        if (!buffer.write(i))
            continue;
    }

    count.fetch_add(1, std::memory_order_acq_rel);
}

int main()
{
    std::atomic<int> count;
    count.store(0, std::memory_order_release);
    SWSRNoOverWriteRingBuffer<int> buffer(65536);
    long long sum = 0;
    int dataCount = 0;
    std::jthread t1(addData, std::ref(buffer), std::ref(count));

    while (true) {

        int data = 0;
        if (!buffer.read(data)) {

            if (count.load(std::memory_order_acquire) == 1)
                break;

            continue;
        }
        sum += data;
        ++dataCount;
    }
    
    if (dataCount != 131072 || sum != 8589869056)
        return 1;

    return 0;
}