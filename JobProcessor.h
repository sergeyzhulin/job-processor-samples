#pragma once
#include <EngineAssert.h>
#include <set>
#include "FunctionJob.h"
#include "FunctionJobManager.h"
#include <ThreadSupport.h>
#include <ThreadSafety.h>
#include <TracySupport.h>

using RecursiveMutex = Core::ThreadSafety::RecursiveMutex;

class IJobProcessor
{
public:
/**
* Allows to queue timed jobs to complete in specified time in milliseconds
* Can be configured to execute once, endless repeatable or repeat specified times
* @method QueueJob
* @param {long} timeInMilliSeconds - time in seconds, time specify delaying before execution for job
* @param {function} job - function to be executed as job
* @param {string} jobName - name of job for debug or diagnostics purposes
* @param {bool} repeatable - if false, job will be executed once and repeatCount is ignored
* if true, job will be repeatable, if repeatCount is zero or undefined, job will be endless or repeatCount will
* contains amount of executions
* @param {number} repeatCount - if 'repeatable' parameter set to true repeatCount can be set to positive number,
* or zero, or undefined
* @return {jobId} this value is only need in situations when developer wants to have possibility
* to cancel this job later
*/

	virtual int QueueJob(long timeInMilliSeconds, JobDelegate job, const std::string& jobName, bool repeatable = false, int repeatCount = 0) = 0;
	virtual int QueueJob(JobDelegate job) = 0;

/**
* Allows to cancel job from execution
* It is necessary to store returned value from queueJob method and pass this value to cancelJob method
* @method CancelJob
* @param {jobId} job id - job to be cancelled
*/

	virtual void CancelJob(int jobId) = 0;

/**
* Allows to cancel all queued jobs
* @method CancelAllJobs
*/
	virtual void CancelAllJobs() = 0;
	virtual ~IJobProcessor() = default;
};

class JobProcessor : public IJobProcessor
{
public: 

	int QueueJob(long timeInMilliSeconds, JobDelegate job, const std::string& jobName, bool repeatable = false, int repeatCount = 0) override;
	int QueueJob(JobDelegate job) override;
	void CancelJob(int jobId) override;
	void CancelAllJobs() override;

	void Tick();
	void Update();
	void SetNow(uint64_t now);
	void SetTestTime();

	JobProcessor(uint64_t quota = 0);
	JobProcessor(const JobProcessor&) = delete;
	JobProcessor(JobProcessor&&) = delete;
	JobProcessor& operator=(JobProcessor&&) = delete;
	JobProcessor& operator=(const JobProcessor&) = delete;

private:

	uint64_t GetCurrentMilliseconds();
	JobOperation<FunctionJob>* AllocOperation(FunctionJob* job, bool isCancel, JobOperation<FunctionJob>* next);
	void FreeOperation(JobOperation<FunctionJob>* operation);
	int QueueOperation(FunctionJob* functionJob, bool isCancel, long timeInMillisec = 0, int jobId = 0, JobDelegate job = nullptr, const std::string& jobName = "", bool repeatable = false, int repeatCount = 0);
	int QueueOperationUnsafe(FunctionJob* functionJob, bool isCancel, long timeInMillisec = 0, int jobId = 0, JobDelegate job = nullptr, const std::string& jobName = "", bool repeatable = false, int repeatCount = 0);
	bool ExecuteJob();
	bool IsJobCancelled(FunctionJob* job);
	bool InsideQuota();

private:

	mutable ENGINE_TRACY_SHARED_LOCKABLE(RecursiveMutex, _queueOperationsGuard);

	uint64_t _quota = 0;
	uint64_t _now = 0;
	uint64_t _awaitingTime = std::numeric_limits<int>::max();
	std::set<FunctionJob*, FunctionJobComparer> _jobsQueue;
	FunctionJobManager _jobsManager;
	JobOperation<FunctionJob>* _queueOperations = nullptr;
	JobOperation<FunctionJob>* _queueOperationsTail = nullptr;
	std::stack<JobOperation<FunctionJob>*> _operationsCache;
	bool _useTestTime = false;
};

static JobProcessor _mainJobProcessor(10);
