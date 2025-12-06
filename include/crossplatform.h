#ifndef CROSS_PLATFORM_H
#define CROSS_PLATFORM_H

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#ifdef _WIN32
typedef HMODULE library_handle_t;
#else
typedef void* library_handle_t;
#endif

library_handle_t CpLoadLibrary(const char* path);
void* CpGetProcAddress(library_handle_t handle, const char* name);
void CpFreeLibrary(library_handle_t handle);
const char* CpGetLibraryExtension();

#endif