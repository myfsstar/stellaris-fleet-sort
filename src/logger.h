#pragma once
#include <cstdint>

namespace fslog {
void Init(const wchar_t* dllDir);
void Shutdown();
void Info(const char* fmt, ...);
void Error(const char* fmt, ...);
}
