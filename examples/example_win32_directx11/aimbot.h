#pragma once
#include <Windows.h>
#include <vector>
#include <string>
#include <iostream>
#include <TlHelp32.h>
#include <thread>
#include <atomic>
#include <mutex>
#include <future>
#include <algorithm>

class AimbotAI
{
private:
    std::vector<DWORD_PTR> baseAddresses;
    HANDLE processHandle;
    DWORD processId;
    std::atomic<bool> isInitialized;
    std::atomic<bool> shouldStop;
    std::thread workThread;
    std::mutex addressesMutex;

    // Memory region structure for parallel scanning
    typedef struct _MEMORY_REGION
    {
        DWORD_PTR dwBaseAddr;
        DWORD_PTR dwMemorySize;
    } MEMORY_REGION;

    // Convert AOB pattern string to byte array with wildcard tracking
    struct PatternByte
    {
        BYTE value;
        bool isWildcard;
    };

    std::vector<PatternByte> ParseAoBPattern(const std::string& pattern)
    {
        std::vector<PatternByte> result;
        std::string byteString = "";

        for (size_t i = 0; i < pattern.length(); i++)
        {
            if (pattern[i] == ' ' || pattern[i] == '\t')
            {
                if (!byteString.empty())
                {
                    PatternByte pb;
                    if (byteString == "?" || byteString == "??")
                    {
                        pb.value = 0xFF;
                        pb.isWildcard = true;
                    }
                    else
                    {
                        try
                        {
                            pb.value = static_cast<BYTE>(std::stoul(byteString, nullptr, 16));
                            pb.isWildcard = false;
                        }
                        catch (...)
                        {
                            pb.value = 0xFF;
                            pb.isWildcard = true;
                        }
                    }
                    result.push_back(pb);
                    byteString = "";
                }
            }
            else
            {
                byteString += pattern[i];
            }
        }

        // Handle last byte
        if (!byteString.empty())
        {
            PatternByte pb;
            if (byteString == "?" || byteString == "??")
            {
                pb.value = 0xFF;
                pb.isWildcard = true;
            }
            else
            {
                try
                {
                    pb.value = static_cast<BYTE>(std::stoul(byteString, nullptr, 16));
                    pb.isWildcard = false;
                }
                catch (...)
                {
                    pb.value = 0xFF;
                    pb.isWildcard = true;
                }
            }
            result.push_back(pb);
        }

        return result;
    }

    // Simple pattern matching (supports wildcards)
    int Memfind(const BYTE* source, SIZE_T sourceSize, const std::vector<PatternByte>& pattern)
    {
        if (pattern.size() > sourceSize) return -1;

        for (SIZE_T i = 0; i <= sourceSize - pattern.size(); i++)
        {
            bool match = true;
            for (size_t j = 0; j < pattern.size(); j++)
            {
                if (!pattern[j].isWildcard && source[i + j] != pattern[j].value)
                {
                    match = false;
                    break;
                }
            }
            if (match) return static_cast<int>(i);
        }
        return -1;
    }

    // AOB Scan function - optimized with parallel scanning (like ElwaMem)
    std::vector<DWORD_PTR> FastAoBScan(const std::vector<PatternByte>& pattern, bool readable = true, bool writable = true)
    {
        std::vector<DWORD_PTR> results;

        if (!IsProcessValid())
            return results;

        // Use full address space scan
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        DWORD_PTR startAddress = reinterpret_cast<DWORD_PTR>(si.lpMinimumApplicationAddress);
        DWORD_PTR endAddress = reinterpret_cast<DWORD_PTR>(si.lpMaximumApplicationAddress);

        // Collect memory regions first
        std::vector<MEMORY_REGION> memoryRegions;
        MEMORY_BASIC_INFORMATION mbi;
        DWORD_PTR dwAddress = startAddress;

        while (VirtualQueryEx(processHandle, reinterpret_cast<LPCVOID>(dwAddress), &mbi, sizeof(mbi)) && dwAddress < endAddress)
        {
            if ((mbi.State == MEM_COMMIT) && !(mbi.Protect & PAGE_GUARD) && mbi.Protect != PAGE_NOACCESS)
            {
                bool isReadable = (mbi.Protect & PAGE_READONLY) ||
                    (mbi.Protect & PAGE_READWRITE) ||
                    (mbi.Protect & PAGE_EXECUTE_READ) ||
                    (mbi.Protect & PAGE_EXECUTE_READWRITE);

                bool isWritable = (mbi.Protect & PAGE_READWRITE) ||
                    (mbi.Protect & PAGE_EXECUTE_READWRITE) ||
                    (mbi.Protect & PAGE_WRITECOPY) ||
                    (mbi.Protect & PAGE_EXECUTE_WRITECOPY);

                if (isReadable && (!writable || isWritable))
                {
                    memoryRegions.push_back({ reinterpret_cast<DWORD_PTR>(mbi.BaseAddress), mbi.RegionSize });
                }
            }
            dwAddress = reinterpret_cast<DWORD_PTR>(mbi.BaseAddress) + mbi.RegionSize;
        }

        // Parallel processing of memory regions
        std::mutex mtx;
        auto processRegion = [&](MEMORY_REGION region) {
            std::unique_ptr<BYTE[]> memoryData(new BYTE[region.dwMemorySize]);
            SIZE_T bytesRead = 0;

            if (ReadProcessMemory(processHandle, reinterpret_cast<LPCVOID>(region.dwBaseAddr), memoryData.get(), region.dwMemorySize, &bytesRead) && bytesRead > 0)
            {
                DWORD_PTR offset = 0;
                int matchOffset;

                while ((matchOffset = Memfind(memoryData.get() + offset, bytesRead - offset, pattern)) != -1)
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    results.push_back(region.dwBaseAddr + offset + matchOffset);
                    offset += matchOffset + 1;
                }
            }
            };

        // Launch threads for each memory region
        std::vector<std::future<void>> futures;
        for (const auto& region : memoryRegions)
        {
            futures.push_back(std::async(std::launch::async, processRegion, region));
        }

        // Wait for all threads to finish
        for (auto& fut : futures)
        {
            fut.get();
        }

        return results;
    }

    // Check if process is still valid
    bool IsProcessValid()
    {
        if (processHandle == nullptr || processHandle == INVALID_HANDLE_VALUE)
            return false;

        DWORD exitCode = 0;
        if (!GetExitCodeProcess(processHandle, &exitCode))
        {
            // Handle is invalid, cleanup
            if (processHandle != nullptr && processHandle != INVALID_HANDLE_VALUE)
            {
                CloseHandle(processHandle);
                processHandle = nullptr;
            }
            isInitialized.store(false);
            shouldStop.store(true);
            return false;
        }

        if (exitCode != STILL_ACTIVE)
        {
            // Process has exited
            if (processHandle != nullptr && processHandle != INVALID_HANDLE_VALUE)
            {
                CloseHandle(processHandle);
                processHandle = nullptr;
            }
            isInitialized.store(false);
            shouldStop.store(true);
            return false;
        }

        return true;
    }

    // Read Int32 from memory
    bool ReadInt32(LONG_PTR address, int& value)
    {
        if (!IsProcessValid())
            return false;

        SIZE_T bytesRead = 0;
        bool success = ReadProcessMemory(processHandle, reinterpret_cast<LPCVOID>(address), &value, sizeof(int), &bytesRead) && bytesRead == sizeof(int);

        // If read fails, check if process is still valid
        if (!success)
        {
            DWORD lastError = GetLastError();
            if (lastError == ERROR_INVALID_HANDLE || lastError == ERROR_PARTIAL_COPY || lastError == ERROR_NOACCESS)
            {
                // Process might have closed or memory is no longer accessible
                if (!IsProcessValid())
                {
                    std::lock_guard<std::mutex> lock(addressesMutex);
                    baseAddresses.clear();
                }
                return false;
            }
        }

        return success;
    }

    // Write Int32 to memory
    bool WriteInt32(LONG_PTR address, int value)
    {
        if (!IsProcessValid())
            return false;

        SIZE_T bytesWritten = 0;
        bool success = WriteProcessMemory(processHandle, reinterpret_cast<LPVOID>(address), &value, sizeof(int), &bytesWritten) && bytesWritten == sizeof(int);

        // If write fails, check if process is still valid
        if (!success)
        {
            DWORD lastError = GetLastError();
            if (lastError == ERROR_INVALID_HANDLE || lastError == ERROR_PARTIAL_COPY || lastError == ERROR_NOACCESS)
            {
                // Process might have closed or memory is no longer accessible
                if (!IsProcessValid())
                {
                    std::lock_guard<std::mutex> lock(addressesMutex);
                    baseAddresses.clear();
                }
                return false;
            }
        }

        return success;
    }

    // Get Process ID by name
    DWORD GetProcessIdByName(const char* processName)
    {
        HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnap == INVALID_HANDLE_VALUE)
            return 0;

        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(PROCESSENTRY32);

        if (Process32First(hSnap, &pe))
        {
            do
            {
                if (_stricmp(pe.szExeFile, processName) == 0)
                {
                    CloseHandle(hSnap);
                    return pe.th32ProcessID;
                }
            } while (Process32Next(hSnap, &pe));
        }

        CloseHandle(hSnap);
        return 0;
    }

    // Get any running game/emulator process ID (checks multiple process names)
    DWORD GetGameProcessId()
    {
        const char* processNames[] = {
            "HD-Player.exe",
            "LdVBoxHeadless.exe",
            "MEmuHeadless.exe",
            "AndroidProcess.exe",
            "aow_exe.exe",
            "NoxVMHandle.exe"
        };

        for (const char* processName : processNames)
        {
            DWORD pid = GetProcessIdByName(processName);
            if (pid != 0)
                return pid;
        }
        return 0;
    }

    // Get main module base address and size
    std::pair<DWORD_PTR, SIZE_T> GetMainModuleInfo(DWORD pid)
    {
        HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
        if (hSnap == INVALID_HANDLE_VALUE)
            return { 0, 0 };

        MODULEENTRY32 me;
        me.dwSize = sizeof(MODULEENTRY32);

        std::pair<DWORD_PTR, SIZE_T> result = { 0, 0 };
        if (Module32First(hSnap, &me))
        {
            // First module is typically the main executable
            result.first = reinterpret_cast<DWORD_PTR>(me.modBaseAddr);
            result.second = me.modBaseSize;
        }

        CloseHandle(hSnap);
        return result;
    }

    // Open process by ID
    bool OpenProcessById(DWORD pid)
    {
        if (processHandle != nullptr && processHandle != INVALID_HANDLE_VALUE)
            CloseHandle(processHandle);

        processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
        if (processHandle != nullptr && processHandle != INVALID_HANDLE_VALUE)
        {
            processId = pid;
            return true;
        }
        return false;
    }

    // Validate if address is still accessible
    bool IsAddressValid(DWORD_PTR address)
    {
        if (address == 0 || !IsProcessValid())
            return false;

        MEMORY_BASIC_INFORMATION mbi;
        if (VirtualQueryEx(processHandle, reinterpret_cast<LPCVOID>(address), &mbi, sizeof(mbi)) == 0)
            return false;

        if (mbi.State != MEM_COMMIT)
            return false;

        if (mbi.Protect == PAGE_NOACCESS || (mbi.Protect & PAGE_GUARD))
            return false;

        return true;
    }

    // Write aim value to address
    void WriteAimValue(DWORD_PTR baseAddr)
    {
        try
        {
            if (baseAddr == 0)
                return;

            // Check process validity first
            if (!IsProcessValid())
            {
                std::lock_guard<std::mutex> lock(addressesMutex);
                baseAddresses.clear();
                return;
            }

            // Validate read address is still accessible
            DWORD_PTR readAddr = baseAddr + 0xF0;
            if (!IsAddressValid(readAddr))
            {
                // Address no longer valid, remove it
                std::lock_guard<std::mutex> lock(addressesMutex);
                baseAddresses.erase(std::remove(baseAddresses.begin(), baseAddresses.end(), baseAddr), baseAddresses.end());
                return;
            }

            // Read current head/aim value
            int headValue = 0;
            if (!ReadInt32(static_cast<LONG_PTR>(readAddr), headValue))
            {
                // If read fails, address might be invalid - remove it
                if (IsProcessValid())
                {
                    std::lock_guard<std::mutex> lock(addressesMutex);
                    baseAddresses.erase(std::remove(baseAddresses.begin(), baseAddresses.end(), baseAddr), baseAddresses.end());
                }
                return;
            }

            if (headValue == 0)
                return;

            // Check if process is still valid before writing
            if (!IsProcessValid())
                return;

            // Validate write address is still accessible
            DWORD_PTR writeAddr = baseAddr - 0x2F4;
            if (!IsAddressValid(writeAddr))
            {
                std::lock_guard<std::mutex> lock(addressesMutex);
                baseAddresses.erase(std::remove(baseAddresses.begin(), baseAddresses.end(), baseAddr), baseAddresses.end());
                return;
            }

            const int repeat = 3; // Reduced to minimize operations

            // Write aim position multiple times for stability
            for (int i = 0; i < repeat; i++)
            {
                if (!IsProcessValid()) break;
                if (!WriteInt32(static_cast<LONG_PTR>(writeAddr), headValue))
                {
                    // If write fails, check if process is still valid
                    if (!IsProcessValid())
                    {
                        // Process closed, exit
                        return;
                    }
                    // Address might be invalid - remove it
                    std::lock_guard<std::mutex> lock(addressesMutex);
                    baseAddresses.erase(std::remove(baseAddresses.begin(), baseAddresses.end(), baseAddr), baseAddresses.end());
                    break;
                }
            }
        }
        catch (...)
        {
            // Silently handle exceptions to prevent crashes
            return;
        }
    }

    // Work function that runs in background thread
    void Work()
    {
        while (!shouldStop.load())
        {
            try
            {
                if (!isInitialized.load())
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    continue;
                }

                // Check if process is still valid before doing any operations
                if (!IsProcessValid())
                {
                    isInitialized.store(false);
                    shouldStop.store(true);
                    break;
                }

                {
                    std::vector<DWORD_PTR> addressesCopy;
                    {
                        std::lock_guard<std::mutex> lock(addressesMutex);
                        addressesCopy = baseAddresses;
                    } // Lock released here

                    for (auto& baseAddr : addressesCopy)
                    {
                        if (shouldStop.load() || !IsProcessValid()) break;
                        WriteAimValue(baseAddr);

                        // Small sleep between addresses to reduce load
                        std::this_thread::sleep_for(std::chrono::microseconds(100));
                    }
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            catch (...)
            {
                // If any exception occurs, stop the thread to prevent crashes
                isInitialized.store(false);
                shouldStop.store(true);
                break;
            }
        }
    }

public:
    AimbotAI() : processHandle(nullptr), processId(0), isInitialized(false), shouldStop(false)
    {
    }

    ~AimbotAI()
    {
        Stop();
        if (processHandle != nullptr && processHandle != INVALID_HANDLE_VALUE)
        {
            CloseHandle(processHandle);
        }
    }
public:
    void Activating() { /* ???? ?????? ????? ?? ???? notification */ }
    void ActivateAimbot() { /* ???? ?????? ????? */ }
    bool aimbotai()
    {
        Activating();
        Stop();

        // Clear old addresses
        {
            std::lock_guard<std::mutex> lock(addressesMutex);
            baseAddresses.clear();
        }

        isInitialized.store(false);

        std::string aobPattern = "FF FF FF FF 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 FF FF FF FF FF FF FF FF 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? 00 00 00 00 00 00 00 00 00 00 00 00 A5 43";

        processId = GetGameProcessId();
        if (processId == 0)
            return false;

        if (!OpenProcessById(processId))
            return false;

        // Verify process is valid after opening
        if (!IsProcessValid())
            return false;

        std::vector<PatternByte> pattern = ParseAoBPattern(aobPattern);
        baseAddresses = FastAoBScan(pattern, true, true);

        std::lock_guard<std::mutex> lock(addressesMutex);
        isInitialized.store(baseAddresses.size() > 0);

        if (isInitialized.load())
        {
            shouldStop.store(false);
            if (workThread.joinable())
                workThread.join();
            workThread = std::thread(&AimbotAI::Work, this);
            workThread.detach();
        }
        ActivateAimbot();
        return isInitialized.load();
    }

    // Start the aimbot work thread
    void Start()
    {
        if (!isInitialized.load())
            return;

        shouldStop.store(false);
        if (workThread.joinable())
            workThread.join();
        workThread = std::thread(&AimbotAI::Work, this);
        workThread.detach();

    }

    void Stop()
    {
        shouldStop.store(true);
        isInitialized.store(false);

        if (workThread.joinable())
        {
            workThread.join();
        }


    }

    bool IsInitialized() const
    {
        return isInitialized.load();
    }
};
