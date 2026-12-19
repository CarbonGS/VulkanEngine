#include "Profiler.h"

void Profiler::AddDuration(const std::string& label, std::chrono::duration<double, std::milli> duration)
{
	accumulated[label] += duration; // add duration if key exists, if not create new key
}

std::chrono::duration<double, std::milli> Profiler::GetElapsed(const std::string& label) const
{
	return accumulated.find(label)->second;
}

#include <iostream>

void Profiler::reset()
{
	for (auto& profile : accumulated)
	{
		profile.second = std::chrono::duration<double, std::milli>::zero();
	}
}

std::chrono::duration<double, std::milli> Profiler::GetElapsedTime(const std::string& label) const
{
	auto profile = accumulated.find(label);

	if (profile != accumulated.end())
	{
		return profile->second;
	}

	return std::chrono::duration<double, std::milli>::zero();
}

ScopedTimer::ScopedTimer(Profiler& profiler_, const std::string& label_) 
	: profiler(profiler_), label(label_), startTime(std::chrono::steady_clock::now()), startCounters(OSCounters::Capture())
{}

ScopedTimer::~ScopedTimer()
{

	auto endTime = std::chrono::steady_clock::now();

	std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
	profiler.AddDuration(label, elapsed);
	
	auto endCounters = OSCounters::Capture();
	auto durationUs = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
	auto faultDelta = endCounters.pageFaults - startCounters.pageFaults; // Page faults that occured during code execution
	auto cycleDelta = endCounters.cpuCycles - startCounters.cpuCycles; // CPU cycles it took to execute for thread to execute instructions

	// High durationUs (microseconds) and cycles (cpu clock ticks - amount of ticks it took for cpu to process instructions)
	// High durationUs and low cycles indicates sleeping or stalled thread (current code is not reason for sleeping/stall - its outside this function/s)
	// faults, minor and major (minor is a temp paused thread that needs to assign virtual address to RAM, major is when loading from a file - data not in ram)

	//std::cout << "DurationUs: " << durationUs << std::endl << "Faults: " << faultDelta << std::endl << "CPU Cycles: " << cycleDelta << std::endl;
}
