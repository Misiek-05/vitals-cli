#pragma once
#include <string>
#include <sstream>
#include <print>

class CPU_DATA {
private:
    std::string name;
    int user;
    int nice;
    int system;
    int idle;
    int iowait;
    int irq;
    int softirq;
    int steal;
    int guest;
    int guest_nice;

public:
    CPU_DATA() {}

    void map(std::istringstream& iss) {
        iss >> this->name >> this->user >> this->nice >> this->system 
            >> this->idle >> this->iowait >> this->irq >> this->softirq 
            >> this->steal >> this->guest >> this->guest_nice;
    }

    friend void print_cpu_data(const CPU_DATA& cpu_data);
};

inline void print_cpu_header() {
    std::print(
        "{:<10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10}\n\r",
        "name", "user", "nice", "system", "idle", "iowait", "irq", "softirq",
        "steal", "guest", "guest_nice"
    );
}

inline void print_cpu_data(const CPU_DATA& cpu_data) {
    std::print(
        "{:<10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10} {:>10}\n\r",
        cpu_data.name, cpu_data.user, cpu_data.nice, cpu_data.system, cpu_data.idle,
        cpu_data.iowait, cpu_data.irq, cpu_data.softirq, cpu_data.steal,
        cpu_data.guest, cpu_data.guest_nice
    );
}