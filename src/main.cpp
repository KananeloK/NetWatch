#include <iostream>
#include <limits>
#include "NetworkMonitor.h"

using namespace std;

int main()
{
    NetworkMonitor monitor;

    int choice = -1;

    while (true)
    {
        monitor.displayMenu();

        if (!(cin >> choice))
        {
            cout << "\nInvalid input! Please enter a number.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            continue;
        }

        switch (choice)
        {
            case 1:
                monitor.checkConnectivity();
                break;

            case 2:
                monitor.monitorLatency();
                break;

            case 3:
                monitor.dnsLookup();
                break;

            case 4:
                monitor.checkTCPConnection();
                break;

            case 5:
                monitor.viewMonitoringHistory();
                break;

           case 6:
                monitor.clearMonitoringHistory();
                break;         
           
           case 0:
                cout << "\nExiting NetWatch. Goodbye!\n";
                return 0;

            default:
                cout << "\nInvalid choice. Select between 0 and 5.\n";
        }
    }

    return 0;
}
