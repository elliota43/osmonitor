//
// Created by elliot on 8/1/26.
//

#include "CPUMonitor.h"
#include <mach/mach.h>
#include <iostream>

CPUMonitor::CPUMonitor() : previousTotalTime{0}, previousIdleTime{0} {
    uint64_t total, idle;
    if (readStat(total, idle)) {
        previousTotalTime = total;
        previousIdleTime = idle;
    }
}

bool CPUMonitor::readStat(uint64_t& totalTime, uint64_t& idleTime) {
    host_cpu_load_info_data_t cpuInfo;
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;

    if (host_statistics(mach_host_self(), HOST_CPU_LOAD_INFO, (host_info_t)&cpuInfo, &count) != KERN_SUCCESS) {
        return false;
    }

    uint64_t user = cpuInfo.cpu_ticks[CPU_STATE_USER];
    uint64_t system = cpuInfo.cpu_ticks[CPU_STATE_SYSTEM];
    uint64_t nice = cpuInfo.cpu_ticks[CPU_STATE_NICE];
    uint64_t idle = cpuInfo.cpu_ticks[CPU_STATE_IDLE];

    idleTime = idle;
    totalTime = user + system + nice + idle;
    return true;
}

void CPUMonitor::update() {
    uint64_t currentTotalTime{0};
    uint64_t currentIdleTime{0};

    if (readStat(currentTotalTime, currentIdleTime)) {
        uint64_t totalDiff = currentTotalTime - previousTotalTime;
        uint64_t idleDiff = currentIdleTime - previousIdleTime;

        if (totalDiff > 0) {
            currentUsage = 100.0 * static_cast<double>(totalDiff - idleDiff) / static_cast<double>(totalDiff);
        }

        previousTotalTime = currentTotalTime;
        previousIdleTime = currentIdleTime;
    }
}

double CPUMonitor::getUsage() const {
    return currentUsage;
}