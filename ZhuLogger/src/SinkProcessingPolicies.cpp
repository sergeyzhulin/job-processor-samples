#include <SinkProcessingPolicies.h>

namespace zhu_test {

    void BestEffortSinkPolicy::processSink(ILogSink& sink, const std::string& line) noexcept {
        // Best-effort: try to write, ignore all errors from the sink.
        try {
            sink.write(line);
        } catch (...) {
            // Intentionally swallow exceptions to prevent logging failures
            // from affecting the rest of the application.
        }
    }

    void FailFastSinkPolicy::processSink(ILogSink& sink, const std::string& line) noexcept {
        // Fail-fast: do not catch exceptions from the sink. If a sink
        // throws, this is treated as a fatal error.
        //
        // Note: from the logger's point of view this is still noexcept,
        // because throwing from here will typically result in std::terminate().
        sink.write(line);
    }
} // namespace zhu_test

