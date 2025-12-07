#pragma once
#include <Logger.h>
#include <assert.h>

namespace zhu_test {
    class DebugAssertPolicy : public ISinkProcessingPolicy {
    public:
        void processSink(ILogSink& sink, const std::string& line) noexcept override {
#ifndef NDEBUG
            try {
                sink.write(line);
            } catch (...) {
                assert(false && "Sink must not throw");
                std::terminate();
            }
#else
            sink.write(line);
#endif
        }
    };
} // namespace zhu_test

