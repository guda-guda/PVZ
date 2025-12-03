// compat_iob.cpp
#include <stdio.h>

extern "C" {

    // 提供 MSVC 风格的 __iob_func，让 EasyX 能拿到 stdin/stdout/stderr
    FILE* __cdecl __iob_func(void) {
        return _iob;   // MinGW 里 _iob 是一个 FILE 数组，前三个是 stdin/out/err
    }

    // 关键：再提供一个指向它的“导入指针”，满足 __imp___iob_func 的引用
    FILE* (__cdecl* __imp___iob_func)(void) = __iob_func;
}
