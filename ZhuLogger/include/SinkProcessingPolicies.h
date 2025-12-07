#pragma once
#include <Logger.h>

namespace zhu_test {

    /**
    * @brief Fail-fast policy: no try/catch, exceptions propagate.
    *
    * This assumes sinks do not throw in normal operation. If a sink
    * throws, the exception will escape process_sink() and typically
    * terminate the application. This is useful in systems where
    * logging failures are considered fatal and should be detected
    * immediately.
    */

    class FailFastSinkPolicy : public ISinkProcessingPolicy {
    public:
        void processSink(ILogSink& sink, const std::string& line) noexcept override;
    };

    /**
     * @brief Best-effort policy: try to write to the sink and ignore errors.
     *
     * Any exception thrown by the sink is caught and silently discarded.
     * This keeps logging from impacting the rest of the application,
     * but sink failures are not reported.
     */
    class BestEffortSinkPolicy : public ISinkProcessingPolicy {
    public:
        void processSink(ILogSink& sink, const std::string& line) noexcept override;
    };

} // namespace zhu_test

