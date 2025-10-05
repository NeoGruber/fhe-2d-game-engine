#pragma once

#include <string>

namespace core {
    namespace Logger {
        void Log(const char* file, int line, const char* func, const std::string& message);
        void Log(const char* file, int line, const char* func, const char* format, ...);
    }  // namespace Logger
}  // namespace core

// Include file, line and function name automatically

#ifndef PROJECT_ROOT_DIR
#define PROJECT_ROOT_DIR ""
#endif

#define __RELFILE__ (__FILE__ + sizeof(PROJECT_ROOT_DIR) - 1)

#define CORE_LOG(FORMAT, ...) core::Logger::Log(__RELFILE__, __LINE__, __func__, FORMAT, ##__VA_ARGS__)
#define CORE_LOGM(TEXT) core::Logger::Log(__RELFILE__, __LINE__, __func__, TEXT)
