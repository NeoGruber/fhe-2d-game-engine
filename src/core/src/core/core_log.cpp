#include "core/core_log.h"

#include <cstdarg>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
    class CLogger {
       public:
        static CLogger& GetInstance() {
            static CLogger instance;
            return instance;
        }

        std::string TrimFilePath(const char* fullPath) {
            constexpr const char* base = "src/";  // or "engine/", or whatever root you want
            const char* pos = std::strstr(fullPath, base);
            return pos ? std::string(pos) : std::string(fullPath);
        }

        void LogContext(const char* file, int line, const char* func, const std::string& msg) {
            std::cout << "[" << CurrentDateTime() << "] "
                      << "[" << TrimFilePath(file) << ":" << line << " - " << func << "]\n"
                      << msg << "\n"
                      << std::endl;
        }

       private:
        CLogger() = default;

        std::string CurrentDateTime() {
            std::time_t now = std::time(nullptr);
            std::tm tm_struct{};
            //localtime_r(&now, &tm_struct);

            std::ostringstream oss;
            oss << std::put_time(&tm_struct, "%Y-%m-%d %H:%M:%S");
            return oss.str();
        }
    };
}  // namespace

namespace core::Logger {
    void Log(const char* file, int line, const char* func, const std::string& message) {
        CLogger::GetInstance().LogContext(file, line, func, message);
    }

    void Log(const char* file, int line, const char* func, const char* format, ...) {
        char buffer[512];
        va_list args;
        va_start(args, format);
        std::vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);

        CLogger::GetInstance().LogContext(file, line, func, buffer);
    }
}  // namespace core::Logger
