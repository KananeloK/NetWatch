#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <set>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#endif

#include "NetworkMonitor.h"

using namespace std;

void NetworkMonitor::displayMenu()
{
    cout << "\n==================================" << endl;
    cout << "          NETWATCH v1.0" << endl;
    cout << "==================================" << endl;

    cout << "1. Check Network Connectivity" << endl;
    cout << "2. Monitor Network Latency" << endl;
    cout << "3. DNS Lookup" << endl;
    cout << "4. TCP Port Connectivity" << endl;
    cout << "5. View Monitoring History" << endl;
    cout << "0. Exit" << endl;

    cout << "==================================" << endl;
    cout << "Enter your choice: ";
}

void NetworkMonitor::checkConnectivity()
{
    string host;

    cout << "\n========== CONNECTIVITY TEST ==========" << endl;

    cout << "Enter hostname or IPv4 address: ";
    cin >> host;

    // Validate the input before passing it to the system command.
    bool valid = !host.empty() && host[0] != '-';

    for (char character : host)
    {
        if (!isalnum(static_cast<unsigned char>(character)) &&
            character != '.' && character != '-')
        {
            valid = false;
            break;
        }
    }

    if (!valid)
    {
        cout << "\nInvalid hostname or IP address." << endl;
        return;
    }

    cout << "\nTesting connectivity to " << host << "..." << endl;

#ifdef _WIN32
    string command = "ping -n 1 -w 3000 " + host;
#else
    string command = "ping -c 1 -W 3 " + host;
#endif

    int result = system(command.c_str());

    if (result == 0)
    {
        cout << "\n[ONLINE] Host is reachable." << endl;
    }
    else
    {
        cout << "\n[OFFLINE] Host did not respond successfully." << endl;
    }

    cout << "=======================================" << endl;
}
void NetworkMonitor::monitorLatency()
{
    string host;

    cout << "\n========== LATENCY MONITORING ==========" << endl;

    cout << "Enter hostname or IPv4 address: ";
    cin >> host;

    // Validate the hostname or IP address
    bool valid = !host.empty() && host[0] != '-';

    for (char character : host)
    {
        if (!isalnum(static_cast<unsigned char>(character)) &&
            character != '.' && character != '-')
        {
            valid = false;
            break;
        }
    }

    if (!valid)
    {
        cout << "\nInvalid hostname or IP address." << endl;
        return;
    }

    cout << "\nMeasuring latency to " << host << "..." << endl;
    cout << "Sending 4 ping requests...\n" << endl;

#ifdef _WIN32
    string command = "ping -n 4 -w 3000 " + host;
#else
    string command = "ping -c 4 -W 3 " + host;
#endif

    int result = system(command.c_str());

    if (result == 0)
    {
        cout << "\nLatency test completed." << endl;
    }
    else
    {
        cout << "\nLatency test unsuccessful." << endl;
        cout << "The host may be unreachable or blocking ping requests." << endl;
    }

    cout << "========================================" << endl;
}
void NetworkMonitor::dnsLookup()
{
    string hostname;

    cout << "\n============== DNS LOOKUP ==============" << endl;

    cout << "Enter domain name: ";
    cin >> hostname;

#ifdef _WIN32
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        cout << "\nFailed to initialize Windows networking." << endl;
        return;
    }
#endif

    addrinfo hints{};
    addrinfo* results = nullptr;

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(
        hostname.c_str(),
        nullptr,
        &hints,
        &results
    );

    if (status != 0)
    {
        cout << "\nDNS lookup failed." << endl;
        cout << "Could not resolve: " << hostname << endl;

#ifdef _WIN32
        WSACleanup();
#endif
        return;
    }

    set<string> addresses;

    cout << "\nDNS results for: " << hostname << endl;
    cout << "----------------------------------------" << endl;

    for (addrinfo* current = results;
         current != nullptr;
         current = current->ai_next)
    {
        char address[NI_MAXHOST];

        int result = getnameinfo(
            current->ai_addr,
            static_cast<socklen_t>(current->ai_addrlen),
            address,
            sizeof(address),
            nullptr,
            0,
            NI_NUMERICHOST
        );

        if (result == 0)
        {
            addresses.insert(address);
        }
    }

    if (addresses.empty())
    {
        cout << "No IP addresses were returned." << endl;
    }
    else
    {
        for (const string& address : addresses)
        {
            cout << "IP Address: " << address << endl;
        }
    }

    freeaddrinfo(results);

    cout << "----------------------------------------" << endl;
    cout << "DNS lookup completed." << endl;

#ifdef _WIN32
    WSACleanup();
#endif
}