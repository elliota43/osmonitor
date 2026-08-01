//
// Created by elliot on 8/1/26.
//

#ifndef SYSTEM_MONITOR_CPUMONITOR_H
#define SYSTEM_MONITOR_CPUMONITOR_H

#include <cstdint>

class CPUMonitor {
private:
    uint64_t previousTotalTime;
    uint64_t previousIdleTime;
    double currentUsage;

    bool readStat(uint64_t& totalTime, uint64_t& idleTime);

public:
    CPUMonitor();

    void update();

    double getUsage() const;
};


#endif //SYSTEM_MONITOR_CPUMONITOR_H
