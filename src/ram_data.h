#pragma once
#include <sstream>
#include <string>

class RAM_DATA {
private:
    long long MemTotal = 0;
    long long MemAvailable = 0;

public:
    RAM_DATA() = default;

    void setMemTotal(const std::string& line) {
        std::istringstream l(line);
        std::string tmp;
        l >> tmp >> tmp;
        MemTotal = std::stoll(tmp);
    }

    void setMemAvailable(const std::string& line) {
        std::istringstream l(line);
        std::string tmp;
        l >> tmp >> tmp;
        MemAvailable = std::stoll(tmp);
    }

    double getTotalGB() const {
        return static_cast<double>(MemTotal) / (1024.0 * 1024.0);
    }

    double getUsedGB() const {
        return static_cast<double>(MemTotal - MemAvailable) / (1024.0 * 1024.0);
    }

    double getUsagePercent() const {
        if (MemTotal == 0) return 0.0;
        return (static_cast<double>(MemTotal - MemAvailable) / MemTotal) * 100.0;
    }
};