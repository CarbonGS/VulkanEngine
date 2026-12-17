#pragma once
#include <chrono>
#include <unordered_map>
#include <Windows.h>
#include <Psapi.h>

struct OSCounters {
	ULONG64 cpuCycles; // Microsofts' funny way of saying uint64_t
	DWORD pageFaults; // Microsoft again but this time saying uint32_t

	static OSCounters Capture()
	{
		ULONG64 cycles = 0;
		QueryThreadCycleTime(GetCurrentThread(), &cycles); // Get currently cycles

		PROCESS_MEMORY_COUNTERS pmc{}; // holds snapshot of memory usage stats
		GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)); // Write current memory counters from OS to pmc (used for page faults)

		return { cycles, pmc.PageFaultCount };
	}
};

class Profiler {

private:
	std::unordered_map<std::string, std::chrono::steady_clock::time_point> startTime; // map of multiple profilers
	std::unordered_map< std::string, std::chrono::duration<double, std::milli>> accumulated; // map of total execution time per profiler

public:
	Profiler() = default;

	// Called by scoped timer destructor to write down specific profiles stats to our accumulated map 
	void AddDuration(const std::string& label, std::chrono::duration<double, std::milli> duration);

	// Returns time elapsed for specific profiler
	std::chrono::duration<double, std::milli> GetElapsed(const std::string& label) const;

	// Resets every profile accumulated to 0
	void reset(); 

	std::chrono::duration<double, std::milli> GetElapsedTime(const std::string& label) const;	
};

class ScopedTimer
{
private:
	Profiler& profiler;
	std::string label;
	std::chrono::steady_clock::time_point startTime;
	OSCounters startCounters;

public:
	ScopedTimer(Profiler& profiler_, const std::string& label_);
	~ScopedTimer();
};