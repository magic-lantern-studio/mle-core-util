/**
 * @file mlLog.c
 * @ingroup MleCore
 *
 * Implementation of the Magic Lantern logging API.
 */

// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this header file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

/* include system header files */
#if defined(_WINDOWS)
#include <windows.h>
#else
#include <pthread.h>
#endif
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* Include Magic Lantern header files */
#include "mle/mlLog.h"
#include "mle/mlDebug.h"
#include "mle/mlMalloc.h"
#include "mle/mlTime.h"
#if defined(HAVE_LOG4CXX)
#include "mlLogBackend.h"
#endif

/* Guards the destinations, so that lines are not mixed or lost. */
#if defined(_WINDOWS)
static SRWLOCK g_logLock = SRWLOCK_INIT;
#define LOG_LOCK() AcquireSRWLockExclusive(&g_logLock)
#define LOG_UNLOCK() ReleaseSRWLockExclusive(&g_logLock)
#else
static pthread_mutex_t g_logLock = PTHREAD_MUTEX_INITIALIZER;
#define LOG_LOCK() pthread_mutex_lock(&g_logLock)
#define LOG_UNLOCK() pthread_mutex_unlock(&g_logLock)
#endif

static int g_logConsole = 1;
static FILE *g_logFile = NULL;

/* The severity names in the output, and as filter categories. */
static const char *g_logLabel[] = { "ERROR", "WARN", "INFO", "DEBUG" };
static const char *g_logCategory[] = { "error", "warn", "info", "debug" };

void mlLogSetConsole(MlBoolean enable)
{
    LOG_LOCK();
    g_logConsole = enable ? 1 : 0;
    LOG_UNLOCK();
}

MlBoolean mlLogSetFile(const char *path)
{
    FILE *file = NULL;

    if (path != NULL) {
        file = fopen(path, "a");
        if (file == NULL)
            return FALSE;
    }

    LOG_LOCK();
    if (g_logFile != NULL)
        fclose(g_logFile);
    g_logFile = file;
    LOG_UNLOCK();

    return TRUE;
}

MlBoolean mlLogEnabled(MlLogSeverity severity, const char *component)
{
    MleDebugMgrP *filter;

#if defined(HAVE_LOG4CXX)
    /* A configured log4cxx decides, for every severity. */
    int enabled = _mlLog4cxxEnabled(severity, component);

    if (enabled >= 0)
        return enabled ? TRUE : FALSE;
#endif

    if (severity <= ML_LOG_WARN)
        return TRUE;

    filter = mlDebugGlobal();

    /* "*" matches only the filter entries made for every component. */
    return filter != NULL && MLE_DEBUG_MATCH(filter->flags) &&
        mlDebugMatch(filter, component ? component : "*",
            g_logCategory[severity], 0);
}

void mlLogWrite(MlLogSeverity severity, const char *component,
    const char *format, ...)
{
    char line[BUFSIZ];
    char *utc, *cp;
    size_t length, start;
    va_list args;

    if (! mlLogEnabled(severity, component))
        return;

    /* One byte of the buffer is kept back for the newline. */
    utc = mlGetUTC();
    snprintf(line, sizeof(line) - 1, "%s [%s] %s%s", utc, g_logLabel[severity],
        component ? component : "", component ? ": " : "");
    mlFree(utc);

    length = start = strlen(line);
    va_start(args, format);
    vsnprintf(line + length, sizeof(line) - 1 - length, format, args);
    va_end(args);

    for (cp = line; *cp; cp++)
        if (*cp == '\n' || *cp == '\r')
            *cp = ' ';

#if defined(HAVE_LOG4CXX)
    /* log4cxx adds its own time, level and logger name. */
    if (_mlLog4cxxWrite(severity, component, line + start))
        return;
#else
    (void) start;
#endif

    strcpy(cp, "\n");

    LOG_LOCK();
    if (g_logConsole) {
        fputs(line, stderr);
        fflush(stderr);
    }
    if (g_logFile != NULL) {
        fputs(line, g_logFile);
        fflush(g_logFile);
    }
    LOG_UNLOCK();
}
