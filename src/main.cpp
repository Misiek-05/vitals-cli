#include <fstream>
#include <filesystem>
#include <string>
#include <format>
#include <vector>
#include <sstream>
#include <ncurses.h>
#include "cpu_data.h"
#include "ram_data.h"
#include "ui.h"

#define FILE_EXIST(dir) std::filesystem::exists(dir)

using std::string, std::vector;

string get_name(int device_number);
string get_temp(int device_number, int file_number);
string get_fan_RPM(int device_number, int file_number);
string get_voltage(int device_number, int file_number);
string get_power(int device_number, int file_number);

int main() {
    init_ui();
    vector<CPU_DATA> prev_cpu_data;

    while (true) {
        vector<SensorDevice> sensors;
        int device_number = 0;

        while (true) {
            string directory = std::format("/sys/class/hwmon/hwmon{}/", device_number);
            if (!FILE_EXIST(directory)) break;

            SensorDevice dev;
            dev.name = get_name(device_number);

            int file_number = 1;
            while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/temp{}_input", device_number, file_number))) {
                dev.readings.push_back(get_temp(device_number, file_number));
                file_number++;
            }

            file_number = 1;
            while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/fan{}_input", device_number, file_number))) {
                dev.readings.push_back(get_fan_RPM(device_number, file_number));
                file_number++;
            }

            file_number = 1;
            while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/in{}_input", device_number, file_number))) {
                dev.readings.push_back(get_voltage(device_number, file_number));
                file_number++;
            }

            file_number = 1;
            while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/power{}_input", device_number, file_number))) {
                dev.readings.push_back(get_power(device_number, file_number));
                file_number++;
            }

            if (!dev.readings.empty()) {
                sensors.push_back(dev);
            }
            device_number++;
        }

        vector<CPU_DATA> vec_cpu_data;
        std::ifstream stat_file("/proc/stat");

        if (stat_file.is_open()) {
            string line;
            while (getline(stat_file, line)) {
                std::istringstream check_label(line);
                string label;
                check_label >> label;

                if (label.starts_with("cpu")) {
                    CPU_DATA tmp;
                    std::istringstream l(line);
                    tmp.map(l);
                    vec_cpu_data.push_back(tmp);
                } else {
                    break;
                }
            }
        }

        vector<CpuUsageItem> cpu_usages;
        if (prev_cpu_data.size() == vec_cpu_data.size()) {
            for (size_t i = 0; i < vec_cpu_data.size(); ++i) {
                long long total_diff = vec_cpu_data[i].get_total_time() - prev_cpu_data[i].get_total_time();
                long long idle_diff = vec_cpu_data[i].get_idle_time() - prev_cpu_data[i].get_idle_time();

                double usage = 0.0;
                if (total_diff != 0) {
                    usage = static_cast<double>(total_diff - idle_diff) / total_diff * 100.0;
                }
                cpu_usages.push_back({vec_cpu_data[i].get_name(), usage});
            }
        }
        prev_cpu_data = vec_cpu_data;

        RAM_DATA ram_data;
        std::ifstream mem_file("/proc/meminfo");
        if (mem_file.is_open()) {
            bool MemTotal = false, MemAvailable = false;
            string line;
            while (getline(mem_file, line)) {
                if (line.starts_with("MemTotal:")) {
                    ram_data.setMemTotal(line);
                    MemTotal = true;
                } else if (line.starts_with("MemAvailable:")) {
                    ram_data.setMemAvailable(line);
                    MemAvailable = true;
                }
                if (MemTotal && MemAvailable) break;
            }
        }

        draw_ui(sensors, cpu_usages, ram_data);

        if (getch() == 'q') {
            break;
        }
    }

    endwin();
    return 0;
}

string get_name(int device_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/name", device_number);
    std::ifstream name_file(directory);
    if (name_file.is_open()) {
        string name;
        getline(name_file, name);
        return name;
    }
    return "UNKNOWN";
}

string get_temp(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/temp{}_input", device_number, file_number);
    std::ifstream temp_file(directory);
    if (temp_file.is_open()) {
        string line;
        getline(temp_file, line);
        if (line.empty()) line = "0";
        double temp = std::stod(line) / 1000.0;
        return std::format("temp{}: {:.1f} °C", file_number, temp);
    }
    return "";
}

string get_fan_RPM(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/fan{}_input", device_number, file_number);
    std::ifstream fan_file(directory);
    if (fan_file.is_open()) {
        string line;
        getline(fan_file, line);
        return std::format("fan{}: {} RPM", file_number, line);
    }
    return "";
}

string get_voltage(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/in{}_input", device_number, file_number);
    std::ifstream voltage_file(directory);
    if (voltage_file.is_open()) {
        string line;
        getline(voltage_file, line);
        double voltage = std::stod(line) / 1000.0;
        return std::format("in{}: {:.3f} V", file_number, voltage);
    }
    return "";
}

string get_power(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/power{}_input", device_number, file_number);
    std::ifstream power_file(directory);
    if (power_file.is_open()) {
        string line;
        getline(power_file, line);
        double power = std::stod(line) / 1000000.0;
        return std::format("power{}: {:.2f} W", file_number, power);
    }
    return "";
}