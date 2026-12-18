
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// Extracts a simple quoted string value associated with a JSON key.
// Returns false if the key or value is missing, or the output buffer is too small.
static inline bool cloud_json_string(
    const char *json,
    const char *key,
    char *out,
    size_t cap)
{
    if (json == NULL || key == NULL || out == NULL || cap == 0) {
        return false;
    }

    char pat[32];

    int written = snprintf(
        pat,
        sizeof(pat),
        "\"%s\"",
        key
    );

    if (written < 0 || (size_t)written >= sizeof(pat)) {
        return false;
    }

    const char *p = strstr(json, pat);

    if (p == NULL) {
        return false;
    }

    p = strchr(p + strlen(pat), ':');

    if (p == NULL) {
        return false;
    }

    p = strchr(p, '"');

    if (p == NULL) {
        return false;
    }

    p++;

    const char *e = strchr(p, '"');

    if (e == NULL) {
        return false;
    }

    size_t n = (size_t)(e - p);

    if (n >= cap) {
        return false;
    }

    memcpy(out, p, n);
    out[n] = '\0';

    return true;
}
