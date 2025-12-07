#pragma once
#include <Logger.h>
#include <fstream>

namespace zhu_test {

    class FileSink : public ILogSink {
    public:
        /**
         * @brief Construct a file sink that appends to the given file.
         *
         * @param file_path Path to the log file.
         */
        explicit FileSink(const std::string& file_path);

        void write(const std::string& message) LOG_SINK_NOEXCEPT override;

    private:
        std::ofstream m_stream;
    };
} // namespace zhu_test

