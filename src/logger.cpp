#include "logger.h"
#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <mutex>

namespace fslog {

static std::mutex g_logMtx;
static FILE* g_logFile = nullptr;
static LARGE_INTEGER g_qpcFreq{};
static LARGE_INTEGER g_qpcStart{};

void Init(const wchar_t* dllDir) {
    std::lock_guard<std::mutex> lk(g_logMtx);
    QueryPerformanceFrequency(&g_qpcFreq);
    QueryPerformanceCounter(&g_qpcStart);

    wchar_t path[MAX_PATH] = {};
    lstrcpynW(path, dllDir, MAX_PATH);
    lstrcatW(path, L"\\fleet_sort.log");
    g_logFile = _wfopen(path, L"wb");
    if (g_logFile) {
        const unsigned char bom[3] = {0xEF, 0xBB, 0xBF};
        fwrite(bom, 1, 3, g_logFile);
        fflush(g_logFile);
    }
}

void Shutdown() {
    std::lock_guard<std::mutex> lk(g_logMtx);
    if (g_logFile) {
        fclose(g_logFile);
        g_logFile = nullptr;
    }
}

static void WriteLine(const char* level, const char* fmt, va_list ap) {
    std::lock_guard<std::mutex> lk(g_logMtx);
    if (!g_logFile) return;

    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    double ms = 0.0;
    if (g_qpcFreq.QuadPart > 0) {
        ms = double(now.QuadPart - g_qpcStart.QuadPart) * 1000.0 / double(g_qpcFreq.QuadPart);
    }

    fprintf(g_logFile, "[%9.2f ms][tid=%lu][%s] ", ms, GetCurrentThreadId(), level);
    vfprintf(g_logFile, fmt, ap);
    fputc('\n', g_logFile);
    fflush(g_logFile);
}

void Info(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    WriteLine("INFO", fmt, ap);
    va_end(ap);
}

void Error(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    WriteLine("ERR ", fmt, ap);
    va_end(ap);
}

} // namespace fslog
