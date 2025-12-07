#pragma once
#include <FileSink.h>

namespace zhu_test {

    FileSink::FileSink(const std::string& file_path)
        : m_stream(file_path, std::ios::out | std::ios::app) {
        // If opening fails, m_stream.is_open() will be false
    }

    void FileSink::write(const std::string& message) LOG_SINK_NOEXCEPT {
        if (!m_stream.is_open()) {
            return;
        }

        m_stream << message;
        m_stream.flush();
    }
} // namespace zhu_test

