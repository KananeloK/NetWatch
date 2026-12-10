#ifndef NETWORKMONITOR_H
#define NETWORKMONITOR_H

class NetworkMonitor
{
public:
    void displayMenu();
    void checkConnectivity();
    void monitorLatency();
    void dnsLookup();
};

#endif