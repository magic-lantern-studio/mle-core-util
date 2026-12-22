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

// Unit tests for the log file in mlLogFile.h.

#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <sys/stat.h>

#include <fstream>
#include <iterator>
#include <string>

#include "gtest/gtest.h"

#include "mle/mlLogFile.h"

#define CATEGORY "mleLogTest"
#define NAME     "myLogFile"
#define TAG      "test_c"

static std::string readFile(const std::string &path) {
    std::ifstream in(path);
    return std::string(std::istreambuf_iterator<char>(in),
                       std::istreambuf_iterator<char>());
}

class LogFileTest : public ::testing::Test {
  protected:
    void SetUp() override {
        _unlink(CATEGORY);
        m_log = mlLogFileCreate(CATEGORY, NAME, TAG);
        ASSERT_NE(nullptr, m_log);
        mlLogFileSetDirectory(m_log, ".");
    }

    void TearDown() override {
        if (m_log)
            mlLogFileDelete(m_log);
        _unlink(CATEGORY);
    }

    MleLogFileP *m_log = nullptr;
};

TEST_F(LogFileTest, DescriptorKeepsItsNames) {
    EXPECT_STREQ(CATEGORY, mlLogFileGetCategory(m_log));
    EXPECT_STREQ(NAME, mlLogFileGetName(m_log));
    EXPECT_STREQ(TAG, mlLogFileGetTag(m_log));
    EXPECT_STREQ(".", mlLogFileGetDirectory(m_log));
    mlLogFileSetTag(m_log, "other");
    EXPECT_STREQ("other", mlLogFileGetTag(m_log));
}

TEST_F(LogFileTest, OpenAndClose) {
    EXPECT_FALSE(mlLogFileClose(m_log));
    EXPECT_TRUE(mlLogFileOpen(m_log));
    EXPECT_EQ(0, _access(CATEGORY, 0));
    EXPECT_TRUE(mlLogFileClose(m_log));
    EXPECT_FALSE(mlLogFileClose(m_log));
}

TEST_F(LogFileTest, EachMessageIsALine) {
    ASSERT_TRUE(mlLogFileOpen(m_log));
    for (int i = 0; i < 10; i++)
        mlLogFilePrintf(m_log, "Test %d\n", i);
    ASSERT_TRUE(mlLogFileClose(m_log));

    std::ifstream in(CATEGORY);
    int count = 0;
    for (std::string line; std::getline(in, line); count++) {
        EXPECT_NE(std::string::npos, line.find(TAG " " NAME "[")) << line;
        EXPECT_NE(std::string::npos,
            line.find("]: Test " + std::to_string(count))) << line;
    }
    EXPECT_EQ(10, count);
}

TEST_F(LogFileTest, ReopeningAppends) {
    for (const char *text : { "first", "second" }) {
        ASSERT_TRUE(mlLogFileOpen(m_log));
        mlLogFilePrintf(m_log, "%s", text);
        ASSERT_TRUE(mlLogFileClose(m_log));
    }
    std::string text = readFile(CATEGORY);
    EXPECT_NE(std::string::npos, text.find("first"));
    EXPECT_NE(std::string::npos, text.find("second"));
}

TEST_F(LogFileTest, LongMessageIsTruncated) {
    ASSERT_TRUE(mlLogFileOpen(m_log));
    std::string big(4 * BUFSIZ, 'a');
    mlLogFilePrintf(m_log, "%s", big.c_str());
    ASSERT_TRUE(mlLogFileClose(m_log));

    std::string text = readFile(CATEGORY);
    ASSERT_FALSE(text.empty());
    EXPECT_GT(text.size(), static_cast<size_t>(BUFSIZ) / 2);
    EXPECT_LE(text.size(), static_cast<size_t>(BUFSIZ));
    EXPECT_EQ('\n', text.back());
}

TEST_F(LogFileTest, OpenCreatesTheDirectory) {
    const char *dir = "mlLogTestDir";
    const std::string path = std::string(dir) + "\\" + CATEGORY;
    _unlink(path.c_str());
    _rmdir(dir);

    mlLogFileSetDirectory(m_log, dir);
    EXPECT_TRUE(mlLogFileOpen(m_log));
    EXPECT_TRUE(mlLogFileClose(m_log));

    // The file can be written again, so it is not read-only.
    struct _stat info;
    ASSERT_EQ(0, _stat(path.c_str(), &info));
    EXPECT_TRUE(info.st_mode & _S_IWRITE);
    _unlink(path.c_str());
    EXPECT_EQ(0, _rmdir(dir));
}

TEST_F(LogFileTest, OpenFailsWithoutTheParentDirectory) {
    mlLogFileSetDirectory(m_log, "no\\such\\directory");
    EXPECT_FALSE(mlLogFileOpen(m_log));
}
