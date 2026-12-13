#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <cctype>
#include <cstdio>
#include <sstream>
using namespace std;
using ll = long long;
namespace fs = std::filesystem;


fs::path getDataPath() {
    const char* home = getenv("HOME");

    if (!home || !*home) throw runtime_error("Could not determine home directory");

    return fs::path(home) / "linux-system-stats";
}

struct gpuStats {
    double usage = -1;
    double temperature = -1;
    ll totalMemory = -1;
    ll usedMemory = -1;
    double power = -1;
};

struct card {
    string vendor;
    string name;
    fs::path path;
};

gpuStats nvidiaStats(const card& gpu){
    gpuStats stats{};
    string pci = fs::canonical(gpu.path).filename().string();

    string command = "nvidia-smi -i " + pci + " --query-gpu=utilization.gpu,temperature.gpu,memory.total,memory.used,power.draw" + " --format=csv,noheader,nounits | tr ',' ' '";

    FILE* commandResult = popen(command.c_str(), "r");
    if (!commandResult) return {};

    string output;
    char read[256];

    while(fgets(read, sizeof(read), commandResult)){
        output += read;
    }

    pclose(commandResult);

    stringstream ss(output);
    ss >> stats.usage;
    ss >> stats.temperature;
    ss >> stats.totalMemory;
    ss >> stats.usedMemory;
    ss >> stats.power;
    return stats;
}

gpuStats amdStats(const card& gpu) {
    gpuStats stats{};

    ifstream usage(gpu.path / "gpu_busy_percent");
    if (usage) usage >> stats.usage;

    ifstream vram(gpu.path / "mem_info_vram_total");
    if (vram) vram >> stats.totalMemory;

    ifstream used(gpu.path / "mem_info_vram_used");
    if (used) used >> stats.usedMemory;

    fs::path hwmonPath = gpu.path / "hwmon";

    if (fs::exists(hwmonPath)) {
        for (const auto& current : fs::directory_iterator(hwmonPath)) {
            double value;

            ifstream temp(current.path() / "temp1_input");
            if (temp >> value) {
                stats.temperature = value / 1000.0;
            }

            ifstream power(current.path() / "power1_average");
            if (power >> value) {
                stats.power = value / 1000000.0;
            }

            break;
        }
    }

    return stats;
}

gpuStats getGPUStats(const card& gpu) {
    if (gpu.vendor == "NVIDIA") return nvidiaStats(gpu);
    if (gpu.vendor == "AMD") return amdStats(gpu);
    
    return {};
}

vector<card> detectGPUs(){
    vector<card> cards;
    for(auto const& current: fs::directory_iterator("/sys/class/drm")){
        card c;
        string card = current.path().filename().string();

        bool isCard = true;
        if (!card.starts_with("card") || card.size() <= 4) isCard = false;
        for(int i = 4; i<card.size(); i++){
            if (!isdigit(card[i])) {
                isCard = false;
                break;
            }
        }

        if (isCard) {
            c.name = card;
        }
        else continue;

        ifstream vendorCode("/sys/class/drm/" + card + "/device/vendor");
        if (!vendorCode) continue;
        string code;
        getline(vendorCode, code);

        if (code=="0x1002") {
            c.vendor = "AMD";
        }
        else if (code == "0x10de"){
            c.vendor = "NVIDIA";
        }
        else if (code == "0x8086"){
            c.vendor = "Intel";  // sad gamer cry
        }
        else {
            c.vendor = "Unknown"; // temu gpu card
        }

        c.path = "/sys/class/drm/" + card + "/device";

        cards.push_back(c);
    }

    return cards;
}

void gpuCSV(vector<card>& cards) {
    fs::path dataPath = getDataPath();
    fs::create_directories(dataPath);
    fs::path csvPath = dataPath / "gpu_stats.csv";

    bool writeHeader = !fs::exists(csvPath) || fs::file_size(csvPath) == 0;
    
    ofstream csvFile(csvPath, ios::app);

    if (!csvFile.is_open()) {
        throw runtime_error("could not open the CSV file :(\n");
    }
    
    if (writeHeader) {
        csvFile << "timestamp,gpu_name,vendor,pci_address,gpu_usage_percent,temperature_c,total_vram_bytes,used_vram_bytes,power_w\n";
    }

    auto now = chrono::system_clock::now();
    
    auto milliseconds = chrono::duration_cast<chrono::milliseconds>(now.time_since_epoch()).count() % 1000;

    auto time = chrono::system_clock::to_time_t(now);
    tm localTime = *localtime(&time);

    for(auto& gpu:cards) {
        if (gpu.vendor != "NVIDIA" && gpu.vendor != "AMD") continue;
        
        csvFile << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
        csvFile << "." << setfill('0') << setw(3) << milliseconds << ",";
        csvFile << fixed << setprecision(2);

        gpuStats curr = getGPUStats(gpu);
        string pci = fs::canonical(gpu.path).filename().string();
        csvFile << gpu.name << ',';
        csvFile << gpu.vendor << ',';
        csvFile << pci << ',';
        csvFile << curr.usage << ',';
        csvFile << curr.temperature << ',';
        csvFile << curr.totalMemory << ',';
        csvFile << curr.usedMemory << ',';
        csvFile << curr.power << '\n';
    }
}