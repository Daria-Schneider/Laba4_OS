#include "crossplatform.h"

#ifdef _WIN32

library_handle_t CpLoadLibrary(const char* path) {
    return LoadLibraryA(path);
}

void* CpGetProcAddress(library_handle_t handle, const char* name) {
    return (void*)GetProcAddress(handle, name);
}

void CpFreeLibrary(library_handle_t handle) {
    FreeLibrary(handle);
}

const char* CpGetLibraryExtension() {
    return ".dll";
}

#else

library_handle_t CpLoadLibrary(const char* path) {
    return dlopen(path, RTLD_LAZY);
}

void* CpGetProcAddress(library_handle_t handle, const char* name) {
    return dlsym(handle, name);
}

void CpFreeLibrary(library_handle_t handle) {
    dlclose(handle);
}

const char* CpGetLibraryExtension() {
    return ".so";
}

#endif