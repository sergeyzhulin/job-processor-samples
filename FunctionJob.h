#pragma once

#include <string>
#include <functional>

using JobDelegate = std::function<void(void)>;

template <class TJob>
struct JobOperation {
	JobOperation(TJob* job, bool isCancel, JobOperation<TJob>* next) 	{
		_job = job;
		_isCancel = isCancel;
		_next = next;
	}

	TJob* _job = nullptr;
	bool _isCancel = false;
	JobOperation<TJob>* _next = nullptr;
};

class FunctionJob{

public:
	FunctionJob(JobDelegate job, const std::string& jobName, long repeatIn = 0, int repeatCount = 0);
	void Setup(JobDelegate job, const std::string& jobName, long repeatIn = 0, int repeatCount = 0);
	void Execute() { return _job(); }
 private:
	
	static int _lastId;

public:
	int _id = 0;
	JobDelegate _job;
	std::string _jobName;
	long _repeatIn = 0;
	int _repeatCount = 0;
	uint64_t _queueTime = 0;
	long _inTime = 0;
	uint64_t _executionTime = 0;
	long _remainingTime = 0;
	bool _cancelled = false;
	JobOperation<FunctionJob>* _queueOP = nullptr;
};

struct FunctionJobComparer final
{
	bool operator()(FunctionJob* left, FunctionJob* right) const
	{
		if (left->_executionTime == right->_executionTime) {
			return left < right;
		}
		return left->_executionTime < right->_executionTime;
	}
};
