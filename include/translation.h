#pragma once

extern "C" {
    char* translation(long x);
    void free_translation_result(char* ptr);
}