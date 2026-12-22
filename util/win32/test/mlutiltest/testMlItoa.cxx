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

// Unit tests for mlItoa().

#include <limits.h>

#include <string>

#include "gtest/gtest.h"

#include "mle/mlItoa.h"

static std::string convert(int value, int base) {
    char text[34];
    EXPECT_EQ(text, mlItoa(value, text, base));
    return text;
}

TEST(MlItoaTest, Decimal) {
    EXPECT_EQ("0", convert(0, 10));
    EXPECT_EQ("7", convert(7, 10));
    EXPECT_EQ("-120", convert(-120, 10));
    EXPECT_EQ(std::to_string(INT_MAX), convert(INT_MAX, 10));
    EXPECT_EQ(std::to_string(INT_MIN), convert(INT_MIN, 10));
}

TEST(MlItoaTest, OtherBases) {
    EXPECT_EQ("101", convert(5, 2));
    EXPECT_EQ(std::string(31, '1'), convert(INT_MAX, 2));
    EXPECT_EQ("17", convert(15, 8));
    EXPECT_EQ("7fffffff", convert(INT_MAX, 16));
    EXPECT_EQ("z", convert(35, 36));
}

TEST(MlItoaTest, BadBaseIsEmpty) {
    for (int base : { -1, 0, 1, 37 })
        EXPECT_EQ("", convert(5, base)) << base;
}
