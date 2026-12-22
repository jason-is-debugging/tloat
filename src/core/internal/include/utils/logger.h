//   Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//   Licensed under the Apache License, Version 2.0 (the "License");
//   you may not use this file except in compliance with the License.
//   You may obtain a copy of the License at
//
//        https://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in writing, software
//   distributed under the License is distributed on an "AS IS" BASIS,
//   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//   See the License for the specific language governing permissions and
//   limitations under the License.
//
//   Contributors:
//   Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//

#pragma once
#pragma once

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <utility>

#ifdef _WIN32
#  include <io.h>
#  define TLOAT_ISATTY(f) _isatty(_fileno(f))
#else
#  include <unistd.h>
#  define TLOAT_ISATTY(f) isatty(fileno(f))
#endif

namespace tloat::core::utils {

enum class LogLevel : int {
    Trace = 0,
    Debug,
    Info,
    Warn,
    Error,
    Fatal,
};

namespace detail {

inline LogLevel& level_ref() {
    static auto level = LogLevel::Info; // default log level
    return level;
}

inline std::mutex& mutex_ref() {
    static std::mutex m;
    return m;
}

inline const char* level_tag(const LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Trace:
        return "TRACE";
    case LogLevel::Debug:
        return "DEBUG";
    case LogLevel::Info:
        return "INFO ";
    case LogLevel::Warn:
        return "WARN ";
    case LogLevel::Error:
        return "ERROR";
    case LogLevel::Fatal:
        return "FATAL";
    }
    return "?????";
}

inline const char* level_ansi(const LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Trace:
        return "\033[37m";
    case LogLevel::Debug:
        return "\033[36m";
    case LogLevel::Info:
        return "\033[32m";
    case LogLevel::Warn:
        return "\033[33m";
    case LogLevel::Error:
        return "\033[31m";
    case LogLevel::Fatal:
        return "\033[1;35m";
    }
    return "\033[0m";
}

inline bool color_enabled() noexcept {
    static const bool enabled = [] {
        if (std::getenv("NO_COLOR"))
            return false;
#ifdef _WIN32
        return true;
#else
        return TLOAT_ISATTY(stdout) != 0;
#endif
    }();
    return enabled;
}

inline std::string timestamp() {
    using namespace std::chrono;
    const auto now = system_clock::now();
    const auto t = system_clock::to_time_t(now);
    const auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

template <typename... Args>
std::string join(Args&&... args) {
    std::ostringstream oss;
    if constexpr (sizeof...(Args) > 0) {
        (oss << ... << std::forward<Args>(args));
    }
    return oss.str();
}

inline void emit(LogLevel level, const std::string& msg) {
    if (static_cast<int>(level) < static_cast<int>(level_ref()))
        return;
    const std::string line =
        "[" + timestamp() + "] [" + level_tag(level) + "] " + msg + "\n";

    std::lock_guard lk(mutex_ref());
    std::ostream& os = (level >= LogLevel::Error) ? std::cerr : std::cout;
    if (color_enabled())
        os << level_ansi(level);
    os << line;
    if (color_enabled())
        os << "\033[0m";
    os.flush();
}

} // namespace detail

inline void set_level(const LogLevel level) noexcept {
    detail::level_ref() = level;
}

inline LogLevel get_level() noexcept {
    return detail::level_ref();
}

template <typename... Args>
void t_trace(Args&&... args) {
    detail::emit(LogLevel::Trace, detail::join(std::forward<Args>(args)...));
}

template <typename... Args>
void t_debug(Args&&... args) {
    detail::emit(LogLevel::Debug, detail::join(std::forward<Args>(args)...));
}

template <typename... Args>
void t_info(Args&&... args) {
    detail::emit(LogLevel::Info, detail::join(std::forward<Args>(args)...));
}

template <typename... Args>
void t_warn(Args&&... args) {
    detail::emit(LogLevel::Warn, detail::join(std::forward<Args>(args)...));
}

template <typename... Args>
void t_error(Args&&... args) {
    detail::emit(LogLevel::Error, detail::join(std::forward<Args>(args)...));
}

template <typename... Args>
void t_fatal(Args&&... args) {
    detail::emit(LogLevel::Fatal, detail::join(std::forward<Args>(args)...));
}

} // namespace tloat::core::utils