#pragma once
#include <Logger.h>
#include <tests/MemorySink.h>
#include <tests/ThrowingSink.h>
#include <SinkProcessingPolicies.h>
#include <assert.h>
#include <iostream>

#define TEST_ASSERT(cond, msg)                                      \
    do {                                                            \
        if (!(cond)) {                                              \
            std::cerr << "Test failed: " << (msg) << std::endl;     \
            std::abort();                                           \
        }                                                           \
    } while (false)

namespace zhu_test {

    // -------------------------------------------------------------
    // Test 1: basic single-thread logging
    // -------------------------------------------------------------

    void test_single_thread_basic() {

        Logger logger; // default policy (BestEffortSinkPolicy)
        auto sink = std::make_unique<MemorySink>();
        auto sink_raw = sink.get();
        logger.addSink(std::move(sink));

        logger.info("Hello ", 123);
        logger.error("Oops");

        const auto count = sink_raw->size();
        TEST_ASSERT(count == 2, "Expected exactly 2 log entries");

        auto messages = sink_raw->copyMessages();
        // Check that the messages contain severity tags.
        auto has_info = messages[0].find("INFO") != std::string::npos;
        auto has_error = messages[1].find("ERROR") != std::string::npos;
        TEST_ASSERT(has_info, "First message should contain INFO");
        TEST_ASSERT(has_error, "Second message should contain ERROR");

        std::cout << "test_single_thread_basic passed\n";
    }

    // -------------------------------------------------------------
    // Test 2: user-defined type logging
    // -------------------------------------------------------------

    struct MyType { int value; };

    std::ostream& operator<<(std::ostream& os, const MyType& t) {
        return os << "MyType(" << t.value << ")";
    }

    void test_user_type_logging() {

        Logger logger;
        auto sink = std::make_unique<MemorySink>();
        auto sink_raw = sink.get();
        logger.addSink(std::move(sink));

        MyType t{ 777 };
        logger.debug("Value = ", t);

        TEST_ASSERT(sink_raw->size() == 1, "Expected exactly 1 log entry");

        auto messages = sink_raw->copyMessages();
        auto contains_type = messages[0].find("MyType(") != std::string::npos;
        auto contains_value = messages[0].find("777") != std::string::npos;
        TEST_ASSERT(contains_type, "Logged message should mention MyType");
        TEST_ASSERT(contains_value, "Logged message should contain value 777");

        std::cout << "test_user_type_logging passed\n";
    }

    // -------------------------------------------------------------
    // Test 3: multi-threaded logging
    // -------------------------------------------------------------

    void test_multi_thread() {

        Logger logger;
        auto sink = std::make_unique<MemorySink>();
        MemorySink* sink_raw = sink.get();
        logger.addSink(std::move(sink));

        const size_t thread_count = 8;
        const size_t per_thread_logs = 50;

        std::vector<std::thread> threads;
        threads.reserve(thread_count);

        for (size_t t = 0; t < thread_count; ++t) {
            threads.emplace_back([&logger, t, per_thread_logs]() {
                for (size_t i = 0; i < per_thread_logs; ++i) {
                    logger.info("T", t, " #", i);
                }
                });
        }

        for (auto& th : threads) {
            th.join();
        }

        const std::size_t expected = thread_count * per_thread_logs;

        const std::size_t actual = sink_raw->size();
        TEST_ASSERT(actual == expected, "Unexpected number of log entries in multi-thread test");

        std::cout << "test_multi_thread passed\n";
    }

    // -------------------------------------------------------------
    // Test 4: BestEffortSinkPolicy should swallow sink exceptions
    // -------------------------------------------------------------

    void test_best_effort_policy_swallows_exceptions() {

        // Explicitly construct a logger with BestEffortSinkPolicy, even
        // if it is the default, to make the test intention clear.
        auto policy = std::make_unique<BestEffortSinkPolicy>();
        Logger logger(std::move(policy));

        auto throwingSink = std::make_unique<ThrowingSink>();
        ThrowingSink* throwing_raw = throwingSink.get();
        logger.addSink(std::move(throwingSink));

        auto memorySink = std::make_unique<MemorySink>();
        MemorySink* memory_raw = memorySink.get();
        logger.addSink(std::move(memorySink));

        // This call should not terminate the program, even though the
        // first sink throws. BestEffortSinkPolicy is expected to catch
        // and ignore the exception and still process the second sink.
        logger.info("Message that will hit both sinks");

        // Throwing sink must have been called at least once.
        TEST_ASSERT(throwing_raw->called_count() > 0, "ThrowingSink was not invoked");

        // Memory sink should still receive exactly one message.
        TEST_ASSERT(memory_raw->size() == 1, "MemorySink did not receive the expected message");

        std::cout << "test_best_effort_policy_swallows_exceptions passed\n";
    }

} // namespace zhu_test

