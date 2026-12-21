/**
 * @file mlLogBackend.h
 * @ingroup MleCore
 *
 * The private interface between the logging API (mlLog.c) and its optional
 * log4cxx backend (mlLogLog4cxx.cxx). It is not installed.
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

#ifndef __MLE_LOGBACKEND_H_
#define __MLE_LOGBACKEND_H_

#include "mle/mlLog.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Ask log4cxx whether a message would be written. Returns 1 or 0, or -1 if
 * the application has not configured log4cxx for this component, in which
 * case the built-in output applies.
 */
int _mlLog4cxxEnabled(MlLogSeverity severity, const char *component);

/*
 * Give a message to log4cxx. Returns 0 if log4cxx is not configured for the
 * component, so that the caller writes the message itself.
 */
int _mlLog4cxxWrite(MlLogSeverity severity, const char *component,
    const char *message);

#ifdef __cplusplus
}
#endif

#endif /* __MLE_LOGBACKEND_H_ */
