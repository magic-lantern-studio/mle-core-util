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

// Unit tests for getopt(), which mlutil supplies on Windows only.

#include <windows.h>

#include <initializer_list>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#include "mle/mlGetopt.h"

namespace {

class MlGetoptTest : public ::testing::Test {
  protected:
    // Set the command line. An optind of 0 starts a new scan.
    void arguments(std::initializer_list<const char *> list) {
        m_text.assign(list.begin(), list.end());
        m_text.insert(m_text.begin(), "program");
        m_argv.clear();
        for (std::string &text : m_text)
            m_argv.push_back(&text[0]);
        optind = 0;
    }

    int next(const char *options) {
        return getopt((int) m_argv.size(), m_argv.data(),
            const_cast<char *>(options));
    }

    std::vector<std::string> m_text;
    std::vector<char *> m_argv;
};

} // namespace

TEST_F(MlGetoptTest, NoArguments) {
    arguments({});
    EXPECT_EQ(EOF, next("a"));
    EXPECT_EQ(nullptr, optarg);
}

TEST_F(MlGetoptTest, SeparateAndCombinedOptions) {
    arguments({ "-a", "-bc" });
    EXPECT_EQ('a', next("abc"));
    EXPECT_EQ('b', next("abc"));
    EXPECT_EQ('c', next("abc"));
    EXPECT_EQ(EOF, next("abc"));
}

TEST_F(MlGetoptTest, OptionArgumentWithAndWithoutASpace) {
    arguments({ "-n", "5", "-n6", "-a" });
    EXPECT_EQ('n', next("an:"));
    EXPECT_STREQ("5", optarg);
    EXPECT_EQ('n', next("an:"));
    EXPECT_STREQ("6", optarg);
    EXPECT_EQ('a', next("an:"));
    EXPECT_EQ(nullptr, optarg);
}

TEST_F(MlGetoptTest, UnknownOptionAndMissingArgument) {
    arguments({ "-x", "-n" });
    EXPECT_EQ('?', next("n:"));
    EXPECT_EQ('?', next("n:"));
    EXPECT_EQ(EOF, next("n:"));
}

TEST_F(MlGetoptTest, StopsAtTheFirstFileName) {
    arguments({ "-a", "file", "-b" });
    EXPECT_EQ('a', next("ab"));
    EXPECT_EQ(EOF, next("ab"));
    EXPECT_STREQ("file", optarg);
    EXPECT_EQ(2, optind);
}

TEST_F(MlGetoptTest, DoubleDashEndsTheOptions) {
    arguments({ "-a", "--", "-b" });
    EXPECT_EQ('a', next("ab"));
    EXPECT_EQ(EOF, next("ab"));
    EXPECT_STREQ("-b", optarg);
    EXPECT_EQ(3, optind);
}
