#pragma once
#include <Logger.h>

namespace zhu_test {

    class MemorySink : public ILogSink {
    public:
        void write(const std::string& message) LOG_SINK_NOEXCEPT override {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_messages.emplace_back(message);
        }

        std::size_t size() const {
            std::lock_guard<std::mutex> lock(m_mutex);
            return m_messages.size();
        }

        std::vector<std::string> copyMessages() const {
            std::lock_guard<std::mutex> lock(m_mutex);
            return m_messages;
        }

    private:
        mutable std::mutex m_mutex;
        std::vector<std::string> m_messages;
    };
} // namespace zhu_test

