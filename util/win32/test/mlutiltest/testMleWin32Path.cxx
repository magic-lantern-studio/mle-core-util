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

// Unit tests for MleWin32Path.

#include <memory>
#include <string>

#include "gtest/gtest.h"

#include "mle/MleWin32Path.h"

namespace {

const MlChar *ml(const std::string &text) {
    return (const MlChar *) text.c_str();
}

std::string str(const MlChar *text) {
    return (const char *) text;
}

} // namespace

TEST(MleWin32PathTest, NewPathIsEmpty) {
    MleWin32Path path;
    EXPECT_EQ("", str(path.getPath()));
    EXPECT_EQ("", str(path.getPlatformPath()));
    EXPECT_EQ("", str(path.getFilename()));
    EXPECT_EQ("", str(path.getURL()));
    EXPECT_FALSE(path.isAbsolutePath());
}

TEST(MleWin32PathTest, DrivePathFromWindows) {
    MleWin32Path path(ml("C:\\titles\\intro\\a.dwp"));
    EXPECT_EQ("//C/titles/intro/a.dwp", str(path.getPath()));
    EXPECT_EQ("C:\\titles\\intro\\a.dwp", str(path.getPlatformPath()));
    EXPECT_EQ("a.dwp", str(path.getFilename()));
    EXPECT_TRUE(path.isAbsolutePath());
}

TEST(MleWin32PathTest, DrivePathWithForwardSlashes) {
    MleWin32Path path(ml("C:/titles/a.dwp"));
    EXPECT_EQ("//C/titles/a.dwp", str(path.getPath()));
    EXPECT_EQ("C:/titles/a.dwp", str(path.getPlatformPath()));
    EXPECT_TRUE(path.isAbsolutePath());
}

TEST(MleWin32PathTest, RelativePathFromWindows) {
    MleWin32Path path(ml("titles\\a.dwp"));
    EXPECT_EQ("titles/a.dwp", str(path.getPath()));
    EXPECT_EQ("a.dwp", str(path.getFilename()));
    EXPECT_FALSE(path.isAbsolutePath());

    EXPECT_EQ(MLE_S_OK, path.setPlatformPath(ml("..\\b.dwp")));
    EXPECT_EQ("../b.dwp", str(path.getPath()));
}

TEST(MleWin32PathTest, CrossPlatformPaths) {
    MleWin32Path path(ml("/titles/a.dwp"), false);
    EXPECT_EQ("/titles/a.dwp", str(path.getPath()));
    EXPECT_EQ("\\titles\\a.dwp", str(path.getPlatformPath()));

    EXPECT_EQ(MLE_S_OK, path.setPath(ml("titles/b.dwp")));
    EXPECT_EQ("titles\\b.dwp", str(path.getPlatformPath()));

    EXPECT_EQ(MLE_S_OK, path.setPath(ml("//D/titles/c.dwp")));
    EXPECT_EQ("//D/titles/c.dwp", str(path.getPath()));
    EXPECT_EQ("D:\\titles\\c.dwp", str(path.getPlatformPath()));
    EXPECT_EQ("c.dwp", str(path.getFilename()));
}

// What setPath() makes of a drive must be a path that setPlatformPath() takes.
TEST(MleWin32PathTest, DrivePathCanBeSetAgain) {
    MleWin32Path path(ml("//D/titles/c.dwp"), false);
    const std::string platform = str(path.getPlatformPath());
    EXPECT_EQ("D:\\titles\\c.dwp", platform);
    EXPECT_EQ(MLE_S_OK, path.setPlatformPath(ml(platform)));
}

TEST(MleWin32PathTest, BadPathIsRefusedAndTheOldOneKept) {
    MleWin32Path path(ml("C:\\a.dwp"));
    EXPECT_EQ(MLE_E_UTILLIB_BADFORMAT, path.setPlatformPath(ml("C:a.dwp")));
    EXPECT_EQ(MLE_E_UTILLIB_BADFORMAT, path.setPath(ml("//")));
    EXPECT_EQ(MLE_E_UTILLIB_BADFORMAT, path.setPath(ml("//D")));
    EXPECT_EQ("//C/a.dwp", str(path.getPath()));
    EXPECT_EQ("C:\\a.dwp", str(path.getPlatformPath()));
}

// Longer than the 260 characters of MAX_PATH.
TEST(MleWin32PathTest, LongPathsAreKept) {
    const std::string dir(5000, 'p');
    MleWin32Path path(ml("C:\\" + dir + "\\a.dwp"));
    EXPECT_EQ("//C/" + dir + "/a.dwp", str(path.getPath()));
    EXPECT_EQ(MLE_S_OK, path.setPath(ml("/" + dir + "/b.dwp")));
    EXPECT_EQ("\\" + dir + "\\b.dwp", str(path.getPlatformPath()));
}

TEST(MleWin32PathTest, FactoryAndSystemPath) {
    std::unique_ptr<MlePath> path(MlePath::create(ml("titles/a.dwp")));
    EXPECT_EQ("titles\\a.dwp", str(path->getPlatformPath()));

    const MlePath &system = MlePath::getSystemPath();
    EXPECT_EQ("//", str(system.getPath()).substr(0, 2));
    EXPECT_STRCASEEQ("system32", str(system.getFilename()).c_str());
}
