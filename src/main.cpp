#include "general.hpp"

using namespace std;
namespace fs = std::filesystem;
using ll = long long;

int main(int argc, char* argv[]) {
    int interval = 1;
    bool gpuEnabled = false;
    bool timer = false;
    int time = -1;

    for (int i = 1; i < argc; i++) {
        string option = argv[i];

        if (option == "--interval") {
            if (i + 1 >= argc) {
                cerr << "Interval value is missing\n";
                return -1;
            }

            interval = stoi(argv[++i]);

            if (interval <= 0) {
                cerr << "Interval must be positive\n";
                return -1;
            }
        }
        else if (option == "--gpu") {
            gpuEnabled = true;
        }
        else if (option == "--timer") {
            if (i + 1 >= argc) {
                cerr << "Timer value is missing\n";
                return -1;
            }

            time = stoi(argv[++i]);

            if (time <= 0) {
                cerr << "Timer must be positive\n";
                return -1;
            }
            timer = true;
        }
        else {
            cerr << "Unknown option: " << option << '\n';
            return -1;
        }
    }

    vector<card> cards;
    int curr = 0;

    if (gpuEnabled) {
        cards = detectGPUs();

        for (const auto& c : cards) {
            cout << c.name << " " << c.vendor << " " << c.path << '\n';
        }
    }

    auto start = chrono::steady_clock::now();

    while (!timer || chrono::steady_clock::now() - start < chrono::seconds(time))  {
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

        if (gpuEnabled) gpuCSV(cards);

        if (timer) {
            auto deadline = start + chrono::seconds(time);

            this_thread::sleep_until(min(chrono::steady_clock::now() + chrono::seconds(interval),deadline));
        }
        else {
            this_thread::sleep_for(chrono::seconds(interval));
        }
    }
    
    return 0;
}
