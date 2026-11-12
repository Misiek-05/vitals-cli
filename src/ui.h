#pragma once
#include <string>
#include <vector>
#include "ram_data.h"

struct SensorDevice {
    std::string name;
    std::vector<std::string> readings;
};

struct CpuUsageItem {
    std::string name;
    double usage_percent;
};

void init_ui();
void draw_ui(const std::vector<SensorDevice>& sensors, const std::vector<CpuUsageItem>& cpu_usages, const RAM_DATA& ram);