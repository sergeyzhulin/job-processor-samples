// TestLogger.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <Logger.h>
#include <ConsoleSink.h>
#include <FileSink.h>
#include <tests/UnitTests.h>
#include <iostream>

struct Developer {
    int id = 0;
    std::string name;
    std::string surname;
};

std::ostream& operator<<(std::ostream& os, const Developer& u) {
    return os << "SomeType {id = " << u.id << ", name = '" << u.name << "' }";
}

int main() {
    zhu_test::Logger logger;
    logger.addSink(std::make_unique<zhu_test::ConsoleSink>());
    logger.addSink(std::make_unique<zhu_test::FileSink>("fileSink.log"));

    logger.info("Application started");

    Developer developer{ 777, "Sergey", "Zhulin"};
    logger.debug("Logging user type: ", developer);

    // Demonstrate multi-threaded logging
    const size_t thread_count = 10;
    const size_t messages_per_thread = 100;

    std::vector<std::thread> threads;
    threads.reserve(thread_count);

    for (size_t t = 0; t < thread_count; ++t) {
        threads.emplace_back([t, &logger, messages_per_thread]() {
            for (size_t i = 0; i < messages_per_thread; ++i) {
                logger.info("Thread ", t, " message #", i);
            }
            });
    }

    for (auto& th : threads) {
        th.join();
    }

    zhu_test::test_single_thread_basic();
    zhu_test::test_user_type_logging();
    zhu_test::test_multi_thread();
    zhu_test::test_best_effort_policy_swallows_exceptions();

    std::cout << "All tests passed\n";

    logger.warn("Application shutting down");
    return 0;
}
