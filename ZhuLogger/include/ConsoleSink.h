#pragma once
#include <Logger.h>

namespace zhu_test{

    class ConsoleSink : public ILogSink
    {
    public:
        /**
         * @param to_stderr If true, writes to std::cerr; otherwise to std::cout.
         */
        explicit ConsoleSink(bool to_stderr = false) noexcept;

        void write(const std::string& message) LOG_SINK_NOEXCEPT override;

    private:
        bool m_to_stderr;
    };

} // namespace zhu_test

