#include <Logger.h>
#include <sstream>
#include <chrono>
#include <iomanip> 
#include <SinkProcessingPolicies.h>

namespace zhu_test {

    Logger::Logger(std::unique_ptr<ISinkProcessingPolicy> policy) {
        if (policy) {
            m_policy = std::move(policy);
        } else {
            m_policy = std::make_unique<BestEffortSinkPolicy>();
        }
    }

    void Logger::addSink(std::unique_ptr<ILogSink> sink) {
        if (!sink) {
            return;
        }

        std::lock_guard<std::mutex> lock(m_mutex);
        m_sinks.emplace_back(std::move(sink));
    }

    void Logger::clearSinks() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_sinks.clear();
    }

    void Logger::writeLine(LogLevel level, const std::string& text) {

        constexpr std::size_t kLogFixedOverhead = 64;

        std::string final_line;
        final_line.reserve(kLogFixedOverhead + text.size());

        appendCurrentTimestamp(final_line);
        final_line.append( " [" );
        appendLevel2String(level, final_line);
        final_line.append("] (T");
        appendCurrentTID(final_line);
        final_line.append(") ");
        final_line.append(text);
        final_line.push_back('\n');

        std::lock_guard<std::mutex> lock(m_mutex);
        for (auto& sink : m_sinks) {
            // Delegate per-sink processing to the policy. The policy
            // decides whether to use try/catch, asserts, error reporting,
            // or to fail fast on any sink error.
            m_policy->processSink( *sink, final_line);
        }
    }

    void Logger::appendLevel2String(LogLevel level, std::string& line) {
        switch (level) {
        case LogLevel::Debug:   
            line.append("DEBUG");
            break;
        case LogLevel::Info:
            line.append("INFO");
            break;
        case LogLevel::Warning:
            line.append("WARN");
            break;
        case LogLevel::Error:
            line.append("ERROR");
            break;
        default:
            line.append("UNKNOWN");
            break;
        }
    }

    void Logger::appendCurrentTimestamp(std::string& line) {
        using clock = std::chrono::system_clock;
        const auto now = clock::now();
        const auto time = clock::to_time_t(now);

        // extract milliseconds.
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;

        // use thread-safe variant for each platform.
        std::tm tm_buf{};
#if defined(_WIN32)
        localtime_s(&tm_buf, &time);
#else
        localtime_r(&time, &tm_buf);
#endif

        std::ostringstream oss;
        oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S")
            << '.' << std::setfill('0') << std::setw(3) << ms.count();

        line.append(oss.str());
    }

    void Logger::appendCurrentTID(std::string& line) {
        std::ostringstream oss;
        oss << std::this_thread::get_id();
        line.append( oss.str());
    }

} // namespace zhu_test

