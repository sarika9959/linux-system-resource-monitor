#include <iostream>
#include <fstream>
#include <string>
#include <sys/statvfs.h>
using namespace std;

void getMemoryUsage() {
    ifstream file("/proc/meminfo");
    string label, unit;
    int totalMem = 0, freeMem = 0;

    while (file >> label) {
        if (label == "MemTotal:")
            file >> totalMem >> unit;
        else if (label == "MemAvailable:") {
            file >> freeMem >> unit;
            break;
        } else {
            file.ignore(1000, '\n');
        }
    }

    cout << "===== Memory Usage =====" << endl;
    cout << "Total Memory: " << totalMem / 1024 << " MB" << endl;
    cout << "Used Memory : " << (totalMem - freeMem) / 1024 << " MB" << endl;
    cout << "Free Memory : " << freeMem / 1024 << " MB" << endl;
}

void getDiskUsage() {
    struct statvfs stat;

    if (statvfs("/", &stat) != 0) {
        cout << "\nUnable to fetch disk usage." << endl;
        return;
    }

    unsigned long total = (stat.f_blocks * stat.f_frsize) / (1024 * 1024 * 1024);
    unsigned long free = (stat.f_bfree * stat.f_frsize) / (1024 * 1024 * 1024);
    unsigned long used = total - free;

    cout << "\n===== Disk Usage =====" << endl;
    cout << "Total Disk: " << total << " GB" << endl;
    cout << "Used Disk : " << used << " GB" << endl;
    cout << "Free Disk : " << free << " GB" << endl;
}

int main() {
    getMemoryUsage();
    getDiskUsage();
    return 0;
}