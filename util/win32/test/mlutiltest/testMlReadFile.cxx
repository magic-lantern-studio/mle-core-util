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

// Unit tests for mlReadFile() and mlReadLines().

#include <errno.h>
#include <io.h>
#include <stdlib.h>

#include <fstream>
#include <string>

#include "gtest/gtest.h"

#include "mle/mlReadFile.h"

#define TEST_FILE "mlReadFileTest.txt"

namespace {

class MlReadFileTest : public ::testing::Test {
  protected:
    void TearDown() override { _unlink(TEST_FILE); }

    // Write the bytes as they are, without changing the line ends.
    void write(const std::string &text) {
        std::ofstream(TEST_FILE, std::ios::binary) << text;
    }
};

} // namespace

TEST_F(MlReadFileTest, BinaryKeepsEveryByte) {
    const std::string data("a\r\nb\0\x1a" "c", 7);
    write(data);
    size_t length = 0;
    char *text = mlReadFile(TEST_FILE, 0, 1, 0, &length);
    ASSERT_NE(nullptr, text);
    EXPECT_EQ(data, std::string(text, length));
    EXPECT_EQ('\0', text[length]);
    free(text);
}

TEST_F(MlReadFileTest, TextModeRemovesCarriageReturns) {
    write("one\r\ntwo\r\n");
    size_t length = 0;
    char *text = mlReadFile(TEST_FILE, 1, 0, 0, &length);
    ASSERT_NE(nullptr, text);
    EXPECT_STREQ("one\ntwo\n", text);
    EXPECT_EQ(8u, length);
    free(text);
}

TEST_F(MlReadFileTest, FileOverTheLimitIsRefused) {
    write("12345");
    size_t length = 99;
    errno = 0;
    EXPECT_EQ(nullptr, mlReadFile(TEST_FILE, 0, 0, 4, &length));
    EXPECT_EQ(EFBIG, errno);
    EXPECT_EQ(0u, length);
}

TEST_F(MlReadFileTest, MissingFileIsRefused) {
    size_t length = 99;
    EXPECT_EQ(nullptr, mlReadFile("no\\such\\file", 0, 0, 0, &length));
    EXPECT_EQ(0u, length);
    EXPECT_EQ(nullptr, mlReadLines("no\\such\\file", 0, NULL));
}

TEST_F(MlReadFileTest, LinesHaveNoLineEnds) {
    write("one\r\n\r\nthree\r\n");
    size_t count = 0;
    char **lines = mlReadLines(TEST_FILE, 0, &count);
    ASSERT_NE(nullptr, lines);
    ASSERT_EQ(3u, count);
    EXPECT_STREQ("one", lines[0]);
    EXPECT_STREQ("", lines[1]);
    EXPECT_STREQ("three", lines[2]);
    EXPECT_EQ(nullptr, lines[3]);
    mlFreeLines(lines);
}
