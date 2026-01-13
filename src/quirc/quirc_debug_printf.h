/* file: quirc_debug_printf.h
 * Debug logging for quirc QR code library with intelligent diagnostics
 */
#ifndef QUIRC_DEBUG_PRINTF_H
#define QUIRC_DEBUG_PRINTF_H

#include <Arduino.h>          // pulls in Serial
#include <stdio.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Master enable/disable for all quirc debug output.
 * Set to 0 to disable all debug logging (reduces code size and serial traffic).
 * Set to 1 to enable debug logging.
 */
#ifndef QUIRC_DEBUG_ENABLE
#define QUIRC_DEBUG_ENABLE 1
#endif

/* Simple wrapper - forwards to Serial.write */
static inline int quirc_debug_printf(const char *fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > 0) {
        Serial.write((const uint8_t *)buf, (size_t)n);
    }
    return n;
}

#ifdef __cplusplus
}
#endif

/* Debug logging macros with enable/disable support */
#if QUIRC_DEBUG_ENABLE

/* Standard log output */
#define QUIRC_LOG(...) quirc_debug_printf(__VA_ARGS__)

/* Warning output - indicates a potential problem detected */
#define QUIRC_WARN(msg) quirc_debug_printf("[WARN] " msg "\n")

/* Hint output - provides actionable troubleshooting suggestions */
#define QUIRC_HINT(msg) quirc_debug_printf("[HINT] " msg "\n")

#else /* QUIRC_DEBUG_ENABLE == 0 */

#define QUIRC_LOG(...) ((void)0)
#define QUIRC_WARN(msg) ((void)0)
#define QUIRC_HINT(msg) ((void)0)

#endif /* QUIRC_DEBUG_ENABLE */

#endif /* QUIRC_DEBUG_PRINTF_H */
