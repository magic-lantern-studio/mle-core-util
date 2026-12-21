/**
 * @file mlLogLog4cxx.cxx
 * @ingroup MleCore
 *
 * The optional log4cxx backend of the logging API, built when the CMake
 * option WITH_LOG4CXX is ON. A message of component "name" goes to the
 * logger "mle.name", and one without a component to the logger "mle".
 *
 * The library never configures log4cxx; that belongs to the application,
 * or to a log4cxx.properties file.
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

#include <string>

#include <log4cxx/logger.h>

#include "mlLogBackend.h"

using log4cxx::Level;
using log4cxx::LevelPtr;
using log4cxx::Logger;
using log4cxx::LoggerPtr;

static LoggerPtr loggerFor(const char *component)
{
    return Logger::getLogger(
        component ? std::string("mle.") + component : std::string("mle"));
}

// A logger writes only if it, or an ancestor it adds to, has an appender.
static bool isConfigured(LoggerPtr logger)
{
    while (logger) {
        if (! logger->getAllAppenders().empty())
            return true;
        if (! logger->getAdditivity())
            break;
        logger = logger->getParent();
    }
    return false;
}

static LevelPtr levelFor(MlLogSeverity severity)
{
    switch (severity) {
    case ML_LOG_ERROR: return Level::getError();
    case ML_LOG_WARN:  return Level::getWarn();
    case ML_LOG_INFO:  return Level::getInfo();
    default:           return Level::getDebug();
    }
}

// No exception may reach the C callers.

int _mlLog4cxxEnabled(MlLogSeverity severity, const char *component)
{
    try {
        LoggerPtr logger = loggerFor(component);
        if (! isConfigured(logger))
            return -1;
        return logger->isEnabledFor(levelFor(severity)) ? 1 : 0;
    } catch (...) {
        return -1;
    }
}

int _mlLog4cxxWrite(MlLogSeverity severity, const char *component,
    const char *message)
{
    try {
        LoggerPtr logger = loggerFor(component);
        if (! isConfigured(logger))
            return 0;
        logger->forcedLog(levelFor(severity), std::string(message));
        return 1;
    } catch (...) {
        return 0;
    }
}
