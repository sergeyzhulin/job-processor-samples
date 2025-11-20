#include "JobProcessor.h"

TEST(JobProcessorTests, resumeSimpleJob)
{
	bool bCompleted = false;
	JobProcessor jobProcessor;
	jobProcessor.SetTestTime();
	int job = jobProcessor.QueueJob(
		1, [&bCompleted]() { bCompleted = true; }, "test job");
	jobProcessor.CancelJob(job);
	ASSERT_FALSE(bCompleted);
	jobProcessor.SetNow(2);
	jobProcessor.Tick();
	ASSERT_FALSE(bCompleted);
	jobProcessor.QueueJob( 1, [&bCompleted](){ bCompleted = true; }, "test job");
	jobProcessor.SetNow(4);
	jobProcessor.Tick();
	jobProcessor.SetNow(5);
	jobProcessor.Tick();
	ASSERT_TRUE(bCompleted);
}

TEST(JobProcessorTests, resumeRepeatableJob)
{
	bool bCompleted = false;
	JobProcessor jobProcessor;
	jobProcessor.SetTestTime();
	int job = jobProcessor.QueueJob(
		1, [&bCompleted]() { bCompleted = true; }, "test job");
	jobProcessor.CancelJob(job);
	ASSERT_FALSE(bCompleted);
	jobProcessor.SetNow(2);
	jobProcessor.Tick();
	ASSERT_FALSE(bCompleted);
	jobProcessor.QueueJob(1, [&bCompleted](){ bCompleted = true; }, "test job");
	jobProcessor.SetNow(4);
	jobProcessor.Tick();
	jobProcessor.SetNow(5);
	jobProcessor.Tick();
	ASSERT_TRUE(bCompleted);
}

TEST(JobProcessorTests, resumeRepeatableGameplayJob)
{
	int iCompleted = 0;
	JobProcessor jobProcessor;
	jobProcessor.SetTestTime();
	int job = jobProcessor.QueueJob(
		1, [&iCompleted]() { iCompleted++; }, "test job", true);
	jobProcessor.CancelJob(job);
	ASSERT_EQ(0, iCompleted);
	jobProcessor.SetNow(2);
	jobProcessor.Tick();
	ASSERT_EQ(0, iCompleted);
	jobProcessor.QueueJob( 1, [&iCompleted]() { iCompleted++; }, "test job", true);
	jobProcessor.SetNow(4);
	jobProcessor.Tick();
	jobProcessor.SetNow(5);
	jobProcessor.Tick();
	ASSERT_EQ(2, iCompleted);
	jobProcessor.SetNow(6);
	jobProcessor.Tick();
	jobProcessor.SetNow(7);
	jobProcessor.Tick();
	ASSERT_EQ(4, iCompleted);
	jobProcessor.SetNow(8);
	jobProcessor.Tick();
	jobProcessor.SetNow(9);
	jobProcessor.Tick();
	ASSERT_EQ(6, iCompleted);
}

TEST(JobProcessorTests, cancelResumeInOneFrame)
{
	bool bCompleted = false;
	JobProcessor jobProcessor;
	jobProcessor.SetTestTime();
	int job = jobProcessor.QueueJob(
		1, [&bCompleted]() { bCompleted = true; }, "test job");
	jobProcessor.CancelJob(job);
	jobProcessor.QueueJob( 1, [&bCompleted](){ bCompleted = true; }, "test job");
	ASSERT_FALSE(bCompleted);
	jobProcessor.SetNow(2);
	jobProcessor.Tick();
	jobProcessor.SetNow(4);
	jobProcessor.Tick();
	ASSERT_TRUE(bCompleted);
}

TEST(JobProcessorTests, FunctionJobComparer)
{
	int a = 0;
	int b = 0;

	JobProcessor jobProcessor;
	jobProcessor.SetTestTime();
	jobProcessor.QueueJob(
		3, [&b]() { b = 1; }, "test job");
	jobProcessor.QueueJob(
		1, [&a]() { a = 1; }, "test job");
	jobProcessor.SetNow(2);
	jobProcessor.Tick();
	ASSERT_EQ(a,1);
	ASSERT_EQ(b,0);
}
