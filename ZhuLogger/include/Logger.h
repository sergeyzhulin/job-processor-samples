#pragma once
#include <string>
#include <vector>
#include <memory>
#include <mutex>
#include <sstream>

/**
 * @file logger.h
 * @brief Thread-safe synchronous logger with pluggable sink processing policy.
 */

 /**
  * @brief Optional macro to control whether sinks are allowed to throw or we have 'noexcept' contract
  *
  * In production builds you would typically *not* define
  * LOG_ALLOW_SINK_EXCEPTIONS, and ILogSink::write will be noexcept.
  *
  * In unit tests you can define LOG_ALLOW_SINK_EXCEPTIONS (e.g. via
  * compiler options) to remove noexcept and allow sink implementations
  * to throw and test policies that catch exceptions.
  */

#ifdef LOG_ALLOW_SINK_EXCEPTIONS
#define LOG_SINK_NOEXCEPT
#else
#define LOG_SINK_NOEXCEPT noexcept
#endif

namespace zhu_test{

    /**
     * @brief Log severity level.
     */

	enum class LogLevel {
        Debug,
        Info,
        Warning,
        Error
	};

    /**
     * @brief Abstract sink interface for log message outputs.
     *
     * Custom sinks (e.g. console, file, network) should derive
     * from this interface and implement write().
     */

    class ILogSink {
    public:
        virtual ~ILogSink() = default;

        /**
         * @brief Write a pre-formatted log line to the sink.
         *
         * @param message Full log line including timestamp, level, etc.
         */
        virtual void write(const std::string& message) LOG_SINK_NOEXCEPT = 0;
    };

    /**
     * @brief Abstract policy for processing log sinks.
     *
     * The logger calls processSink() for each registered sink and
     * passes the already formatted log line. The policy decides how
     * to invoke the sink (for example with try/catch, with asserts, custom
     * error reporting, etc)
     */

    class ISinkProcessingPolicy {
    public:
        virtual ~ISinkProcessingPolicy() = default;

        /**
         * @brief Process a single sink for the given log line.
         *
         * @param sink Target sink.
         * @param line Final formatted log line.
         *
         * This method must be noexcept. Any internal exceptions must
         * be contained within the policy implementation.
         */
        virtual void processSink(ILogSink& sink, const std::string& line) noexcept = 0;
    };

    class Logger {
    public:

        /**
          * @brief Construct a logger with a given sink processing policy.
          *
          * @param policy Policy instance. If null, a default BestEffortSinkPolicy
          * will be created internally.
          */
        explicit Logger(std::unique_ptr<ISinkProcessingPolicy> policy = nullptr);
        ~Logger() = default;

        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;

        Logger(Logger&&) = delete;
        Logger& operator=(Logger&&) = delete;

        /**
         * @brief Attach a new sink.
         *
         * @param sink Unique pointer to sink instance. Must be non-null.
         *
         * Thread-safe.
         */
        void addSink(std::unique_ptr<ILogSink> sink);

        /**
         * @brief Remove all sinks.
         *
         * Thread-safe.
         */
        void clearSinks();

        /**
         * @brief Log a message with the given severity level.
         *
         * The message is built using stream insertion (operator<<)
         * for all provided arguments.
         *
         * @tparam Args Types of message parts.
         * @param level Log severity.
         * @param args Message components to be concatenated.
         *
         * Thread-safe. This call blocks until all sinks have written
         * the formatted line.
         */
        template <typename... Args>
        void log(LogLevel level, Args&&... args) {
            std::ostringstream oss;
            (oss << ... << std::forward<Args>(args));
            writeLine(level, oss.str());
        }

        /// Convenience helpers for common levels.
        template <typename... Args>
        void debug(Args&&... args) { log(LogLevel::Debug, std::forward<Args>(args)...); }

        template <typename... Args>
        void info(Args&&... args) { log(LogLevel::Info, std::forward<Args>(args)...); }

        template <typename... Args>
        void warn(Args&&... args) { log(LogLevel::Warning, std::forward<Args>(args)...); }

        template <typename... Args>
        void error(Args&&... args) { log(LogLevel::Error, std::forward<Args>(args)...); }

    private:
        /**
         * @brief Format and write a single log line to all sinks.
         *
         * Internal helper called by the templated log() function.
         */
        void writeLine(LogLevel level, const std::string& text);

        /// Append log level enum to textual representation.
        static void appendLevel2String(LogLevel level, std::string& line);

        /// Append current local timestamp in human-readable format.
        static void appendCurrentTimestamp(std::string& line);

        /// Append a textual representation of the current thread id.
        static void appendCurrentTID(std::string& line);

    private:
        std::vector<std::unique_ptr<ILogSink>> m_sinks;
        std::unique_ptr<ISinkProcessingPolicy> m_policy;
        std::mutex m_mutex;
    };
} // namespace zhu_test

