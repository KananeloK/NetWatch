
#include <iostream>
#include <string>
#include "NetworkMonitor.h"

using namespace std;

int main()
{
    NetworkMonitor monitor;

    int choice;

    do
    {
        monitor.displayMenu();

        cin >> choice;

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
                cout << "\nTCP connectivity selected.\n";
                break;

            case 5:
                cout << "\nMonitoring history selected.\n";
                break;

            case 0:
                cout << "\nExiting NetWatch. Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
