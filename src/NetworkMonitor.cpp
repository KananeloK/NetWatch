#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <set>
#include <fstream>
#include <ctime>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#include "NetworkMonitor.h"

using namespace std;


// ==========================================
// DISPLAY MENU
// ==========================================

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
    cout << "6. Clear Monitoring History\n";
    cout << "0. Exit" << endl;

    cout << "==================================" << endl;
    cout << "Enter your choice: ";
}


// ==========================================
// NETWORK CONNECTIVITY
// ==========================================

void NetworkMonitor::checkConnectivity()
{
    string host;

    cout << "\n========== CONNECTIVITY TEST ==========" << endl;

    cout << "Enter hostname or IPv4 address: ";
    cin >> host;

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

        saveHistory("Connectivity Test", host, "ONLINE");
    }
    else
    {
        cout << "\n[OFFLINE] Host did not respond successfully." << endl;

        saveHistory("Connectivity Test", host, "OFFLINE");
    }

    cout << "=======================================" << endl;
}


// ==========================================
// NETWORK LATENCY
// ==========================================

void NetworkMonitor::monitorLatency()
{
    string host;

    cout << "\n========== LATENCY MONITORING ==========" << endl;

    cout << "Enter hostname or IPv4 address: ";
    cin >> host;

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

        saveHistory("Latency Test", host, "SUCCESSFUL");
    }
    else
    {
        cout << "\nLatency test unsuccessful." << endl;
        cout << "The host may be unreachable or blocking ping requests." << endl;

        saveHistory("Latency Test", host, "FAILED");
    }

    cout << "========================================" << endl;
}


// ==========================================
// DNS LOOKUP
// ==========================================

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

        saveHistory("DNS Lookup", hostname, "FAILED");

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

    saveHistory(
        "DNS Lookup",
        hostname,
        addresses.empty() ? "FAILED" : "SUCCESSFUL"
    );

#ifdef _WIN32
    WSACleanup();
#endif
}


// ==========================================
// TCP PORT CONNECTIVITY
// ==========================================

void NetworkMonitor::checkTCPConnection()
{
    string host;
    string portInput;

    cout << "\nEnter hostname or IP address: ";
    cin >> host;

    cout << "Enter TCP port (1-65535): ";
    cin >> portInput;

    if (portInput.empty())
    {
        cout << "Invalid port.\n";
        return;
    }

    for (char c : portInput)
    {
        if (!isdigit(static_cast<unsigned char>(c)))
        {
            cout << "Port must contain numbers only.\n";
            return;
        }
    }

    int port;


try
{
    size_t processedCharacters;

    port = stoi(portInput, &processedCharacters);

    if (processedCharacters != portInput.length())
    {
        cout << "Invalid port.\n";
        return;
    }
}
catch (...)
{
    cout << "Invalid port.\n";
    return;
}

if (port < 1 || port > 65535)
{
    cout << "Port must be between 1 and 65535.\n";
    return;
}

#ifdef _WIN32
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        cout << "Winsock initialization failed.\n";
        return;
    }
#endif

    addrinfo hints{};
    addrinfo* results = nullptr;

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    string service = to_string(port);

    int lookupResult = getaddrinfo(
        host.c_str(),
        service.c_str(),
        &hints,
        &results
    );

    if (lookupResult != 0)
    {
        cout << "Could not resolve hostname.\n";

        saveHistory(
            "TCP Connection",
            host + ":" + to_string(port),
            "FAILED"
        );

#ifdef _WIN32
        WSACleanup();
#endif
        return;
    }

    bool connected = false;

    for (addrinfo* current = results;
         current != nullptr;
         current = current->ai_next)
    {

#ifdef _WIN32

        SOCKET sock = socket(
            current->ai_family,
            current->ai_socktype,
            current->ai_protocol
        );

        if (sock == INVALID_SOCKET)
            continue;

        int connectionResult = connect(
            sock,
            current->ai_addr,
            static_cast<int>(current->ai_addrlen)
        );

        if (connectionResult == 0)
            connected = true;

        closesocket(sock);

#else

        int sock = socket(
            current->ai_family,
            current->ai_socktype,
            current->ai_protocol
        );

        if (sock < 0)
            continue;

        int connectionResult = connect(
            sock,
            current->ai_addr,
            current->ai_addrlen
        );

        if (connectionResult == 0)
            connected = true;

        close(sock);

#endif

        if (connected)
            break;
    }

    freeaddrinfo(results);

#ifdef _WIN32
    WSACleanup();
#endif

    if (connected)
    {
        cout << "\nTCP connection successful!\n";
        cout << host << " is accepting connections on port "
             << port << ".\n";

        saveHistory(
            "TCP Connection",
            host + ":" + to_string(port),
            "SUCCESSFUL"
        );
    }
    else
    {
        cout << "\nTCP connection failed.\n";

        cout << "No connection was established with "
             << host << " on port " << port << ".\n";

        saveHistory(
            "TCP Connection",
            host + ":" + to_string(port),
            "FAILED"
        );
    }
}


// ==========================================
// VIEW MONITORING HISTORY
// ==========================================

void NetworkMonitor::viewMonitoringHistory()
{
    ifstream historyFile("netwatch_history.txt");

    if (!historyFile)
    {
        cout << "\nNo monitoring history found.\n";
        return;
    }

    string record;

    cout << "\n========== MONITORING HISTORY ==========\n";

    while (getline(historyFile, record))
    {
        cout << record << endl;
    }

    cout << "========================================\n";

    historyFile.close();
}


// ==========================================
// SAVE MONITORING HISTORY
// ==========================================

void NetworkMonitor::saveHistory(
    const string& testType,
    const string& target,
    const string& result
)
{
    ofstream historyFile("netwatch_history.txt", ios::app);

    if (!historyFile)
    {
        cout << "\nError: Could not save monitoring history.\n";
        return;
    }

    time_t now = time(nullptr);

    historyFile << ctime(&now)
                << "Test: " << testType << "\n"
                << "Target: " << target << "\n"
                << "Result: " << result << "\n"
                << "----------------------------------------\n";

    historyFile.close();
}
void NetworkMonitor::clearMonitoringHistory()
{
    char confirmation;

    cout << "\n========== CLEAR MONITORING HISTORY ==========\n";
    cout << "Are you sure you want to clear all monitoring history? (Y/N): ";
    cin >> confirmation;

    if (confirmation == 'Y' || confirmation == 'y')
    {
        ofstream historyFile("netwatch_history.txt", ios::trunc);

        if (historyFile.is_open())
        {
            cout << "\nMonitoring history cleared successfully!\n";
            historyFile.close();
        }
        else
        {
            cout << "\nError: Unable to clear monitoring history.\n";
        }
    }
    else
    {
        cout << "\nHistory clearing cancelled.\n";
    }

    cout << "==============================================\n";
}
