# Overview

**libmlutil** is the Core Utility Library of [Magic Lantern](https://github.com/magic-lantern-studio). The other Magic Lantern libraries are built on it. It gives C and C++ programs the basic types, error codes, diagnostics, memory, file and path services that they share, on Linux and on Windows. These pages describe the public headers of [mle-core-util](https://github.com/magic-lantern-studio/mle-core-util), which are installed in `$MLE_ROOT/include/mle`.

Include a header as `#include "mle/mlTypes.h"` (with `$MLE_ROOT/include` on the include path), and link with `libmlutil`, or with `libmlutild` for a Debug build.

## Types, errors and platform

| Header | Provides |
|--------|----------|
| mlTypes.h | the basic types and their limits |
| mlErrno.h | the result and error codes, and mlSetErrno() / mlGetErrno() |
| mlMacros.h | common macros, such as MLE_MIN(), MLE_MAX(), MLE_ABS() and MLE_ROUND() |
| mlConfig.h | default names and places, such as those of the title templates |
| mle.h, MleUtil.h | the macros that export and import the symbols of the libraries |
| mlPlatformDefs.h | definitions for the platform |

## Diagnostics

| Header | Provides |
|--------|----------|
| mlAssert.h | assertion, warning, error and validation macros, such as MLE_ASSERT() and MLE_VALIDATE_PTR() |
| mlDebug.h | debug categories and levels that an environment variable turns on (MleDebugMgrP, mlDebugCreate(), mlDebugMatch()) |
| mlTrace.h | trace macros for information, warnings and errors |
| mlLogFile.h | log files (mlLogFileCreate(), mlLogFileOpen()) |

## Memory and containers

| Header | Provides |
|--------|----------|
| mlMalloc.h | mlMalloc(), mlCalloc(), mlRealloc() and mlFree() |
| MleMemoryManager.h | MleMemoryManager, and MleBlockMemoryManager for allocations in blocks |
| mlArray.h | MleArray, a template that manages an array of objects |
| mlUnique.h | mlUnique(), which removes the duplicates of an array in place and returns the new count |

## Files and paths

| Header | Provides |
|--------|----------|
| mlFileio.h | the same file I/O names on every platform, and byte order conversions |
| mlReadFile.h | reading a whole file, or its lines (mlReadFile(), mlReadLines(), mlFreeLines()) |
| mlExpandFilename.h | expanding a file name with a tilde, environment variables and strftime(3) notation (mlFilenameExpand()) |
| MlePath.h | MlePath, a file name or Uniform Resource Locator |
| MleLinuxPath.h | MleLinuxPath, the Linux MlePath |
| MleWin32Path.h | MleWin32Path, the Windows MlePath (Windows only) |

## Loading, templates and other utilities

| Header | Provides |
|--------|----------|
| MleDsoLoader.h | MleDSOLoader, which loads dynamic libraries (DSOs and DLLs) |
| MleTemplate.h | MleTemplate and its classes, which generate code from templates |
| mlToken.h | the token types of the debugging utilities |
| mlTime.h | mlGetUTC(), the time in UTC |
| mlItoa.h | mlItoa(), an integer to a string |
| mlGetopt.h | getopt() for Windows (Windows only) |

## Unix manual pages

The same reference is available as section 3 manual pages: [download mlutil-man-pages.tar.gz](mlutil-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p mlutil-man && tar -xzf mlutil-man-pages.tar.gz -C mlutil-man
man -M "$PWD/mlutil-man" mlUnique
~~~~

## About these pages

The reference is generated from the headers as they are, including what only a Debug build (`MLE_DEBUG`) declares. Some declarations have no description yet.
