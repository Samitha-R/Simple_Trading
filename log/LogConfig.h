#ifndef LOG_CONFIG_H
#define LOG_CONFIG_H

#include <vector>

class LogConfig
{
public:
    enum class LogScope { SESSION, FEEDHANDLER, COUNT };
    enum class Severity { NONE, INFO = 1, ERROR = 2 };
    enum class Verbosity { LEVEL1, LEVEL2 };

    struct ScopLogConfig 
    {
        Verbosity verbosity_ = Verbosity::LEVEL1;
        int  severtiy_ = static_cast<int>(Severity::ERROR);
    };

    LogConfig() : scopConfig_(static_cast<int>(LogScope::COUNT)) {}
    void setSeverity(LogScope scope, Severity severity) { scopConfig_[static_cast<int>(scope)].severtiy_ = static_cast<int>(severity); }
    void addSeverity(LogScope scope, Severity severity) { scopConfig_[static_cast<int>(scope)].severtiy_ |= static_cast<int>(severity); }
    void setVerbosity(LogScope scope, Verbosity verbosity) { scopConfig_[static_cast<int>(scope)].verbosity_ = verbosity; }
    int getSeverity(LogScope scope) const { return scopConfig_[static_cast<int>(scope)].severtiy_; }
    bool isLogSeverity(LogScope scope, Severity severity) const{ return (scopConfig_[static_cast<int>(scope)].severtiy_ & static_cast<int>(severity)); }
    Verbosity getVerboSity(LogScope scope) const {return scopConfig_[static_cast<int>(scope)].verbosity_; }

private:
    std::vector<ScopLogConfig> scopConfig_;

};

#endif