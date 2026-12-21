/**
 * @file mlLog.h
 * @ingroup MleCore
 *
 * The Magic Lantern logging API. It may be used from both C and C++.
 *
 * A message has a severity, a component (the subsystem that writes it) and a
 * printf style text. Errors and warnings are always written. Informative and
 * debug messages are written when the debug filter (see mlDebug.h) enables
 * the category "info" or "debug" for the component, for example
 * MLE_DEBUG="mlert.info, dwp.*".
 *
 * Messages go to stderr by default, and also to a file once mlLogSetFile()
 * has been called. All of the functions may be called from several threads.
 *
 * A library built with log4cxx (CMake option WITH_LOG4CXX) hands messages to
 * log4cxx instead, once the application has configured it. The logger is
 * "mle.<component>", and its level then decides what is written: the debug
 * filter, mlLogSetFile() and mlLogSetConsole() do not apply.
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

#ifndef __MLE_LOG_H_
#define __MLE_LOG_H_

#include "mle/mlTypes.h"
#include "mle/MleUtil.h"

#ifdef __cplusplus
extern "C" {
#endif

/** The severity of a message. */
typedef enum
{
    ML_LOG_ERROR,   /**< Something failed. */
    ML_LOG_WARN,    /**< Something is wrong, but work continues. */
    ML_LOG_INFO,    /**< Normal progress. */
    ML_LOG_DEBUG    /**< Detail for developers. */
} MlLogSeverity;

/**
 * Turn output to stderr on or off. It is on by default.
 *
 * @param enable TRUE to write messages to stderr.
 */
EXTERN MLE_UTIL_API void mlLogSetConsole(MlBoolean enable);

/**
 * Write messages to a file as well, appending to it.
 *
 * @param path The file to append to, or NULL to close the current file.
 *
 * @return TRUE is returned on success. If the file cannot be opened, FALSE
 * is returned and the current file, if any, stays in use.
 */
EXTERN MLE_UTIL_API MlBoolean mlLogSetFile(const char *path);

/**
 * Determine whether a message would be written. Use it to avoid preparing
 * an expensive message that the filter would drop.
 *
 * @param severity The severity of the message.
 * @param component The component, or NULL for none. Without a component,
 * only filter entries for every component (such as "info") apply.
 */
EXTERN MLE_UTIL_API MlBoolean mlLogEnabled(MlLogSeverity severity,
    const char *component);

/**
 * Write a message as a single line holding the UTC time, the severity, the
 * component and the text. Newlines in the text become spaces, and a very
 * long line is cut off.
 *
 * @param severity The severity of the message.
 * @param component The component, or NULL for none.
 * @param format A printf style format, followed by its arguments.
 */
EXTERN MLE_UTIL_API void mlLogWrite(MlLogSeverity severity,
    const char *component, const char *format, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 3, 4)))
#endif
    ;

/** Write an error message: MLE_LOG_ERROR(component, format, ...). */
#define MLE_LOG_ERROR(component, ...)                                         \
    mlLogWrite(ML_LOG_ERROR, component, __VA_ARGS__)

/** Write a warning message. */
#define MLE_LOG_WARN(component, ...)                                          \
    mlLogWrite(ML_LOG_WARN, component, __VA_ARGS__)

/** Write an informative message, if the filter enables it. */
#define MLE_LOG_INFO(component, ...)                                          \
    mlLogWrite(ML_LOG_INFO, component, __VA_ARGS__)

/**
 * Write a debug message, if the filter enables it. Without MLE_DEBUG the
 * call is compiled out and its arguments are not evaluated.
 */
#if defined(MLE_DEBUG)
#define MLE_LOG_DEBUG(component, ...)                                         \
    mlLogWrite(ML_LOG_DEBUG, component, __VA_ARGS__)
#else
#define MLE_LOG_DEBUG(component, ...) do { } while (0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* __MLE_LOG_H_ */
