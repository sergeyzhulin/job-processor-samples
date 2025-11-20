#pragma once
#include <unordered_map>
#include <stack>
#include "FunctionJob.h"

class FunctionJobManager{
public:

	FunctionJob* AllocJob(long timeInMilliSeconds, JobDelegate job, const std::string& jobName, bool repeatable = false, int repeatCount = 0);
	void FreeJob(FunctionJob* job);
	FunctionJob* GetJob(int jobId);
	void Clear();

private:
	std::unordered_map<int, FunctionJob*> _jobs;
	std::stack<FunctionJob*> _jobsCache;
};
