#pragma once
#include <ConsoleSink.h>
#include <iostream>

namespace zhu_test{

    ConsoleSink::ConsoleSink(bool to_stderr) noexcept
        : m_to_stderr(to_stderr) {
    }

    void ConsoleSink::write(const std::string& message) LOG_SINK_NOEXCEPT {
        if (m_to_stderr) {
            std::cerr << message;
        } else {
            std::cout << message;
        }
    }
} // namespace zhu_test

