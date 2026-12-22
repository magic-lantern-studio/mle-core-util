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

// Unit tests for MleDSOLoader, which loads DLLs on Windows.

#include <windows.h>

#include <string>

#include "gtest/gtest.h"

#include "mle/MleDsoLoader.h"

namespace {

std::string initialized() {
    char name[64] = "";
    GetEnvironmentVariableA("MLUTILTEST_INITIALIZED", name, sizeof(name));
    return name;
}

// Runs in a process of its own, so that a crash fails only this test.
void loadAndLeave(const std::string &name, const char *prefix) {
    MleDSOLoader loader;
    exit(loader.loadClass(name.c_str(), prefix) != 0 ? 0 : 1);
}

} // namespace

TEST(MleDsoLoaderTest, ClassInADllIsLoadedAndInitialized) {
    static char dir[] = MLUTIL_DSO_DIR "/";
    static char *path[] = { dir, NULL };
    SetEnvironmentVariableA("MLUTILTEST_INITIALIZED", NULL);

    MleDSOLoader loader;
    loader.setSearchList(path);
    EXPECT_EQ(0, loader.loadClass("DsoPlainClass"));
    EXPECT_EQ("DsoPlainClass", initialized());

    // Now it is found in the DLL that is loaded already.
    SetEnvironmentVariableA("MLUTILTEST_INITIALIZED", NULL);
    EXPECT_EQ(0, loader.loadClass("PlainClass", "Dso"));
    EXPECT_EQ("DsoPlainClass", initialized());
}

// The Debug library of a class has the postfix d (DsoDebugClassd.dll). Only a
// Debug build looks for it.
TEST(MleDsoLoaderTest, DebugDllIsLoadedInADebugBuildOnly) {
    static char dir[] = MLUTIL_DSO_DIR "/";
    static char *path[] = { dir, NULL };
    SetEnvironmentVariableA("MLUTILTEST_INITIALIZED", NULL);

    MleDSOLoader loader;
    loader.setSearchList(path);
#ifdef _DEBUG
    EXPECT_EQ(0, loader.loadClass("DsoDebugClass"));
    EXPECT_EQ("DsoDebugClass", initialized());
#else
    EXPECT_NE(0, loader.loadClass("DsoDebugClass"));
    EXPECT_EQ("", initialized());
#endif
}

TEST(MleDsoLoaderTest, ClassThatDoesNotExistIsNotLoaded) {
    MleDSOLoader loader;
    EXPECT_NE(0, loader.loadClass("NoSuchClassAnywhere", "MleNoSuch"));
    EXPECT_NE(0, loader.loadClass("NoSuchClassAnywhere"));
}

// The names are built in buffers of 256 bytes.
TEST(MleDsoLoaderDeathTest, LongClassNamesAreRefused) {
    for (size_t length : { 100, 236, 251, 252, 256, 5000 }) {
        std::string name(length, 'k');
        EXPECT_EXIT(loadAndLeave(name, NULL),
            ::testing::ExitedWithCode(0), "") << length;
        EXPECT_EXIT(loadAndLeave(name, "MleDwp"),
            ::testing::ExitedWithCode(0), "") << length;
    }
}

TEST(MleDsoLoaderTest, LongFileNameAndDirectoryAreNotOpened) {
    static char dir[] = "./";
    static char *paths[] = { dir, NULL };
    EXPECT_EQ(nullptr, MleDSOLoader::loadFile("NoSuchLibrary.dll", paths));
    for (size_t length : { 250, 254, 255, 256, 5000 }) {
        std::string file(length, 'f');
        EXPECT_EQ(nullptr, MleDSOLoader::loadFile(file.c_str(), paths)) << length;
    }
    std::string longDir(300, 'd');
    char *longPaths[] = { &longDir[0], dir, NULL };
    EXPECT_EQ(nullptr, MleDSOLoader::loadFile("NoSuchLibrary.dll", longPaths));
}
