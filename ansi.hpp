#pragma once
#include <iostream>
using namespace std;
using u32 = uint32_t;
using i32 = int32_t;

namespace rang {

// 樣式設定
enum class style {
    reset     = 0,
    bold      = 1,
    dim       = 2,
    italic    = 3,
    underline = 4,
    blink     = 5,
    reversed  = 7,
    conceal   = 8,
    crossed   = 9
};

// 前景色 (Standard)
enum class fg {
    black   = 30, red     = 31, green   = 32, yellow  = 33,
    blue    = 34, magenta = 35, cyan    = 36, gray    = 37,
    reset   = 39
};

// 背景色 (Standard)
enum class bg {
    black   = 40, red     = 41, green   = 42, yellow  = 43,
    blue    = 44, magenta = 45, cyan    = 46, gray    = 47,
    reset   = 49
};

// 高亮度前景色 (Bright)
enum class fgB {
    black   = 90, red     = 91, green   = 92, yellow  = 93,
    blue    = 94, magenta = 95, cyan    = 96, gray    = 97
};

// 高亮度背景色 (Bright)
enum class bgB {
    black   = 100, red     = 101, green   = 102, yellow  = 103,
    blue    = 104, magenta = 105, cyan    = 106, gray    = 107
};

template <typename T>
inline ostream& apply(ostream& os, T v) {
    return os << "\x1b[" << (int)v << "m";
}

inline ostream& operator<<(ostream& os, style v) { return apply(os, v); }
inline ostream& operator<<(ostream& os, fg v)    { return apply(os, v); }
inline ostream& operator<<(ostream& os, bg v)    { return apply(os, v); }
inline ostream& operator<<(ostream& os, fgB v)   { return apply(os, v); }
inline ostream& operator<<(ostream& os, bgB v)   { return apply(os, v); }

inline ostream& reset(ostream& os) {
    return os << style::reset;
}

} // namespace rang

namespace ter {

enum class cursor_move_dir {
    up = 0,    // A
    down = 1,  // B
    right = 2, // C
    left = 3,  // D
    nxtline = 4, // E
    prvline = 5, // F
};

struct cursor_move {
    cursor_move_dir dir;
    u32 count;
};

namespace move {
    inline cursor_move up(u32 n)    { return {cursor_move_dir::up, n}; }
    inline cursor_move down(u32 n)  { return {cursor_move_dir::down, n}; }
    inline cursor_move left(u32 n)  { return {cursor_move_dir::left, n}; }
    inline cursor_move right(u32 n) { return {cursor_move_dir::right, n}; }
    inline cursor_move prvline(u32 n) { return {cursor_move_dir::prvline, n}; }
    inline cursor_move nxtline(u32 n) { return {cursor_move_dir::nxtline, n}; }
    inline cursor_move moveline(i32 n) {
        if (n > 0) return nxtline(n);
        else return prvline(-n);
    }
}

enum class clear {
    current_line = 2,
    until_new_line = 0,
};

inline ostream& operator<<(ostream& os, const cursor_move& v) {
    if (v.count <= 0) return os;
    return os << "\x1b[" << v.count << (char)('A' + (int)v.dir);
}

inline ostream& operator<<(ostream& os, const clear& v) {
    return os << "\x1b[" << (int)v << 'K';
}

inline ostream& hide(ostream& os) {
    return os << "\x1b[?25l";
}

inline ostream& show(ostream& os) {
    return os << "\x1b[?25h";
}

inline ostream& save_pos(ostream& os) {
    return os << "\x1b[s";
}

inline ostream& restore_pos(ostream& os) {
    return os << "\x1b[u";
}

} // namespace ter