#pragma once
#include <string>
#include <sstream>

class CPU_DATA {
private:
    std::string name;
    long long user = 0;
    long long nice = 0;
    long long system = 0;
    long long idle = 0;
    long long iowait = 0;
    long long irq = 0;
    long long softirq = 0;
    long long steal = 0;
    long long guest = 0;
    long long guest_nice = 0;

public:
    CPU_DATA() = default;

    void map(std::istringstream& iss) {
        iss >> this->name >> this->user >> this->nice >> this->system 
            >> this->idle >> this->iowait >> this->irq >> this->softirq 
            >> this->steal >> this->guest >> this->guest_nice;
    }

    std::string get_name() const {
        return this->name;
    }

    long long get_total_time() const {
        return this->user + this->nice + this->system + this->idle + this->iowait + this->irq + this->softirq + this->steal;   
    }

    long long get_idle_time() const {
        return this->idle + this->iowait;
    }
};