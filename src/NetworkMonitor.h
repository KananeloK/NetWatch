#ifndef NETWORKMONITOR_H
#define NETWORKMONITOR_H

#include <string>

class NetworkMonitor
{
public:
    void displayMenu();
    void checkConnectivity();
    void monitorLatency();
    void dnsLookup();
    void checkTCPConnection();
    void viewMonitoringHistory();

    void saveHistory(
        const std::string& testType,
        const std::string& target,
        const std::string& result
    );
    void clearMonitoringHistory();
};

#endif
