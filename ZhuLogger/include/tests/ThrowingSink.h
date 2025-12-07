#pragma once
#include <Logger.h>

#if defined(_MSC_VER)

// MSVC: warning C4297: function assumed not to throw an exception but does
#   define DISABLE_THROW_IN_NOEXCEPT_WARNING \
        __pragma(warning(push))              \
        __pragma(warning(disable:4297))

#   define RESTORE_THROW_IN_NOEXCEPT_WARNING \
        __pragma(warning(pop))

#elif defined(__clang__)

// Clang: treat "non-throwing function can still throw" as part of -Wexceptions
#   define DISABLE_THROW_IN_NOEXCEPT_WARNING        \
        _Pragma("clang diagnostic push")            \
        _Pragma("clang diagnostic ignored \"-Wexceptions\"")

#   define RESTORE_THROW_IN_NOEXCEPT_WARNING \
        _Pragma("clang diagnostic pop")

#elif defined(__GNUC__)

// GCC: warnings around noexcept usually covered by -Wnoexcept
#   define DISABLE_THROW_IN_NOEXCEPT_WARNING        \
        _Pragma("GCC diagnostic push")              \
        _Pragma("GCC diagnostic ignored \"-Wnoexcept\"")

#   define RESTORE_THROW_IN_NOEXCEPT_WARNING \
        _Pragma("GCC diagnostic pop")

#else

// Unknown compiler: do nothing.
#   define DISABLE_THROW_IN_NOEXCEPT_WARNING
#   define RESTORE_THROW_IN_NOEXCEPT_WARNING

#endif

namespace zhu_test {

    class ThrowingSink : public ILogSink {
    public:
        DISABLE_THROW_IN_NOEXCEPT_WARNING
        void write(const std::string& /*message*/) LOG_SINK_NOEXCEPT override {
            ++m_calledCount;
            throw std::runtime_error("Synthetic sink failure");
        }
        RESTORE_THROW_IN_NOEXCEPT_WARNING

        int called_count() const noexcept { 
            return m_calledCount; 
        }

    private:
        int m_calledCount = 0;
    };
} // namespace zhu_test

