#include <print>
#include <fstream>
#include <filesystem>
#include <string>
#include <format>
#include <vector>
#include <sstream>
#include <unistd.h>
#define FILE_EXIST(dir) std::filesystem::exists(dir)

using std::string, std::vector;

string get_name(int device_number);
string get_temp(int device_number, int file_number);
string get_fan_RPM(int device_number, int file_number);
string get_voltage(int device_number, int file_number);
string get_power(int device_number, int file_number);

class CPU_DATA {
private:
    string name;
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
    CPU_DATA() {

    }

    void map(std::istringstream& iss) {
        iss >> this->name;
        iss >> this->user;
        iss >> this->nice;
        iss >> this->system;
        iss >> this->idle;
        iss >> this->iowait;
        iss >> this->irq;
        iss >> this->softirq;
        iss >> this->steal;
        iss >> this->guest;
        iss >> this->guest_nice;
    }

    void print() {
        std::print(
            "{} {} {} {} {} {} {} {} {} {} {}\n",
            name, user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice
        );
    }
};


int main() {

    while (1) {
        int stop = 0;
        int device_number = 0;
        sleep(1);

        while (!stop) {
            string directory = std::format("/sys/class/hwmon/hwmon{}/", device_number);

            if (FILE_EXIST(directory)) {
                string string_to_print = "";
                
                // geting internal device name
                string_to_print.append(get_name(device_number));

                // getting temp temperature
                int file_number = 1;
                while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/temp{}_input", device_number, file_number))) {
                    string_to_print.append(get_temp(device_number, file_number));
                    file_number += 1;
                }
                
                // getting fan RPM
                file_number = 1;
                 while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/fan{}_input", device_number, file_number))) {
                    string_to_print.append(get_fan_RPM(device_number, file_number));
                    file_number += 1;
                } 

                // getting voltage
                file_number = 1;
                while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/in{}_input", device_number, file_number))) {
                    string_to_print.append(get_voltage(device_number, file_number));
                    file_number += 1;
                } 

                //getting power
                file_number = 1;
                while (FILE_EXIST(std::format("/sys/class/hwmon/hwmon{}/power{}_input", device_number, file_number))) {
                    string_to_print.append(get_power(device_number, file_number));
                    file_number += 1;
                } 


                std::print("{}", string_to_print);
                
            } else {
                stop = 1;
            }
            device_number += 1;
        }

        vector<CPU_DATA> vec_cpu_data;
        string directory = "/proc/stat";
        std::ifstream file(directory);

        if (file.is_open()) {
            std::print("name|user|nice|system|idle|iowait|irq|softirq|steal|guest|guest_nice\n");
            while(1) {
                string line;
                getline(file, line);
                
                std::istringstream check_label(line);    
                string label;
                check_label >> label;

                if(label.contains("cpu")) {
                    CPU_DATA tmp;
                    std::istringstream l(line);
                    tmp.map(l);

                    vec_cpu_data.push_back(tmp);
                } else {
                    break;
                }
            }
        } 

        for (auto& cpu_data : vec_cpu_data) {
            cpu_data.print();
        }


    }
}


string get_name(int device_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/name", device_number);
    std::ifstream name_file(directory);

    if (name_file.is_open()) {
        string name;
        getline(name_file, name);
        name_file.close();
        return std::format("[{}]: \n", name);
    } else {
        return std::format("[UNKNOWN]: \n");
    }
}

string get_temp(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/temp{}_input", device_number, file_number);
    std::ifstream temp_file(directory);

    if (temp_file.is_open()) {
        string line;
        getline(temp_file, line);
        if (line.size() == 0) {
            line.append("0");
        }
        double temp = double(stoi(line)) / 1000.0;
        temp_file.close();        
        return std::format(" - temp{}_input: {} C\n",file_number, temp);
    }
    return "";
}

string get_fan_RPM(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/fan{}_input", device_number, file_number);
    std::ifstream fan_file(directory);

    if (fan_file.is_open()) {
        string line;
        getline(fan_file, line);
        fan_file.close();
        return std::format(" - fan{}_input: {} RPM\n",file_number, line);
    }
    return "";
}

string get_voltage(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/in{}_input", device_number, file_number);
    std::ifstream voltage_file(directory);

    if (voltage_file.is_open()) {
        string line;
        getline(voltage_file, line);
        double voltage = (double)stoi(line) / 1000.0;
        voltage_file.close();
        return std::format(" - in{}_input: {} V\n",file_number, voltage);
    }
    return "";
}

string get_power(int device_number, int file_number) {
    string directory = std::format("/sys/class/hwmon/hwmon{}/power{}_input", device_number, file_number);
    std::ifstream power_file(directory);

    if (power_file.is_open()) {
        string line;
        getline(power_file, line);
        double voltage = (double)stoi(line) / 1000000.0;
        power_file.close();
        return std::format(" - power{}_input: {} W\n",file_number, voltage);
    }
    return "";
}