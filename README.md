# NetWatch – Network Monitoring and Diagnostic System



**NetWatch** is a cross-platform, command-line network monitoring and diagnostic application developed in C++17. It provides essential tools for checking network connectivity, monitoring latency, performing DNS lookups, testing TCP port connectivity, and managing monitoring history.



The application is designed to run on both **Windows and Linux (Ubuntu)**.



## Features



NetWatch currently provides six main features:



1. **Network Connectivity Test** – Checks whether a specified host is reachable.

2. **Network Latency Monitoring** – Measures network response times using multiple ping requests.

3. **DNS Lookup** – Resolves domain names into their corresponding IP addresses.

4. **TCP Port Connectivity Test** – Checks whether a specified TCP port accepts connections on a target host.

5. **Monitoring History** – Displays previously recorded network test results.

6. **Clear Monitoring History** – Allows users to clear saved monitoring records with confirmation.



## Technologies Used



- C++17

- Object-Oriented Programming (OOP)

- CMake

- Ninja Build System

- Windows Winsock API

- Linux/POSIX socket API

- Git and GitHub

- Visual Studio Code

- Ubuntu Linux



## Project Structure



```text

NetWatch/

│

├── .vscode/

│   └── tasks.json

│

├── src/

│   ├── main.cpp

│   ├── NetworkMonitor.cpp

│   └── NetworkMonitor.h

│

├── CMakeLists.txt

├── .gitignore

└── README.md

```



## Requirements



- C++17 compatible compiler

- CMake 3.20 or later

- Ninja build system

- Git



### Windows



- Windows 10 or Windows 11

- MSYS2 UCRT64 with GCC

- CMake and Ninja available in PATH



### Linux (Ubuntu)



- Ubuntu Linux

- GCC/G++

- CMake

- Ninja



## Installation and Build



### 1. Clone the Repository



```bash

git clone https://github.com/KananeloK/NetWatch.git

cd NetWatch

```



### 2. Build on Ubuntu



Configure the project:



```bash

cmake -S . -B build -G Ninja

```



Compile:



```bash

cmake --build build

```



Run:



```bash

./build/NetWatch

```



### 3. Build on Windows



Open PowerShell in the project directory.



Configure:



```powershell

cmake -S . -B build-win -G Ninja

```



Compile:



```powershell

cmake --build build-win

```



Run:



```powershell

.\build-win\NetWatch.exe

```



## Application Menu



When NetWatch starts, the following menu is displayed:



```text

==================================

          NETWATCH v1.0

==================================

1. Check Network Connectivity

2. Monitor Network Latency

3. DNS Lookup

4. TCP Port Connectivity

5. View Monitoring History

6. Clear Monitoring History

0. Exit

==================================

Enter your choice:

```



## Monitoring History



NetWatch saves monitoring results in a local file named:



```text

netwatch_history.txt

```



The file records:

- Date and time

- Test type

- Target host or port

- Test result



The history file is generated locally and excluded from Git tracking.



## Cross-Platform Compatibility



NetWatch uses conditional compilation to support operating-system-specific networking functionality.



- Windows networking operations use the Winsock API.

- Linux networking operations use POSIX socket functions.



CMake links the Windows Winsock library (`ws2_32`) when building on Windows.



## Testing



The six application features have been manually tested on both:



- Windows 11

- Ubuntu Linux running in Oracle VirtualBox



All six features passed testing on both platforms.



## Future Improvements



Potential future enhancements include:



- Improved input validation.

- Configurable connection timeouts.

- More detailed latency statistics.

- Exporting monitoring reports.

- A graphical user interface.



## Author



**Kananelo Simon Ketlele**



GitHub: [@KananeloK](https://github.com/KananeloK)



---



*NetWatch – Network Monitoring and Diagnostic System.*





