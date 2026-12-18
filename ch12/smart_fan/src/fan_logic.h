#pragma once

// 0 -> 0, 1..33 -> 33, 34..66 -> 66, above 66 -> 100
static inline int fan_normalize_level(int v)
{
    if (v <= 0) return 0;
    if (v <= 33) return 33;
    if (v <= 66) return 66;
    return 100;
}