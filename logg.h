/*
    logg - simple logging header-only library for personal use.
*/

#ifndef LOGG_H_
#define LOGG_H_

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef enum {
    LOG_TRACE = 0,
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_NONE,
} logg_l;

extern logg_l logg_level;

void logg(logg_l l, const char *fmt, ...);

#endif // LOGG_H

#ifdef LOGG_IMPL

logg_l logg_curr = LOG_TRACE;

static const char* logg_l_colors[] = {
    "\x1b[90m", // TRACE: gray
    "\x1b[34m", // DEBUG: blue
    "\x1b[32m", // INFO:  green
    "\x1b[33m", // WARN: yellow
    "\x1b[31m", // ERROR: red
};

static const char* logg_l_labels[] = {
    "TRACE", "DEBUG", "INFO", "WARN", "ERROR"
};

void logg(logg_l l, const char *fmt, ...) {
    if (l < logg_curr) return;
    printf("%i", logg_curr);

    time_t now = time(NULL);
	struct tm *t = localtime(&now);

	char time_buf[24];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", t);

    const char *color = logg_l_colors[l];
	const char *label = logg_l_labels[l];

    fprintf(stderr, "\x1b[0m%s | %s[%s]\x1b[0m ", time_buf, color, label);

    va_list args;
	va_start(args, fmt);
	vfprintf(stderr, fmt, args);
	va_end(args);

	fprintf(stderr, "\x1b[0m\n");
}

#endif // LOGG_IMPL