#include "general.hpp"
#include "gpu.hpp"

using namespace std;
namespace fs = std::filesystem;
using ll = long long;

int main(int argc, char* argv[]) {
    int interval = 1;
    if (argc == 3) {
        string option = argv[1];
        if (option == "--interval") interval = stoi(argv[2]);
        if (interval<=0) {
            cerr << "Interval must be positive\n";
            return -1;
        }
    }
    
    vector<card> cards = detectGPUs();
    for(const auto& c: cards) {
        cout << c.name << " " << c.vendor << " " << c.path << '\n';
    }
    
    while (true) {
        cpuStats first = getStats();
        this_thread::sleep_for(chrono::milliseconds(100));
        cpuStats second = getStats();

        ll idle1 = first.idle + first.iowait;
        ll idle2 = second.idle + second.iowait;

        ll total1 = totalCPUtime(first);
        ll total2 = totalCPUtime(second);
        
        ll totalDelta = total2 - total1;
        ll idleDelta = idle2 - idle1;

        double cpuUsage = 100.0*(totalDelta-idleDelta)/totalDelta;
        
        loadAvg load = getLoadAvg();
        memStats memStat = getMemoryStats();
        processStats mostMemoryProcess = getMostMemoryConsumingProcess();
        processStats mostCPUConsumingProcess = getMostCPUConsumingProcess();


        writeToCSV(cpuUsage, load, memStat, mostCPUConsumingProcess, mostMemoryProcess);
        this_thread::sleep_for(chrono::seconds(interval));


    }
    
    return 0;
}