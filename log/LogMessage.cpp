#include "LogMessage.h"


SessionCreated::SessionCreated(SessionIDType id, PortType port, std::string_view hostName, std::chrono::system_clock::time_point time) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id), port_(port)
{
    auto size = std::min(hostName.size(), sizeof(hostName_) - 1);
    std::memcpy(hostName_, hostName.data(), size);
    hostName_[size] = '\0';
}