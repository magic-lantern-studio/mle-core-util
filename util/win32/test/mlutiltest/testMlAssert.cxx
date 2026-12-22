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

// Unit tests for the assertion macros in mlAssert.h.

// MLE_THROW uses the THROW macro of MFC on Windows, which these tests do not
// link. Any program without MFC has to supply it.
#define THROW(exception) throw exception

#include <memory>

#include "gtest/gtest.h"

#include "mle/mlTypes.h"
#include "mle/mlAssert.h"

struct TestError {
    TestError(unsigned long v) : value(v) {}
    unsigned long value;
};

static MlBoolean succeed() { return TRUE; }
static MlBoolean fail() { return FALSE; }

// The macros report on stdout, which a death test does not look at.
static void assertFails() {
    _dup2(_fileno(stderr), _fileno(stdout));
    MLE_ASSERT(1 == 2);
}
static void errorFails() {
    _dup2(_fileno(stderr), _fileno(stdout));
    MLE_ERROR(fail());
}

TEST(MlAssertTest, SuccessIsQuiet) {
    ::testing::internal::CaptureStdout();
    MLE_ASSERT(1 == 1);
    MLE_WARN(succeed());
    MLE_ERROR(succeed());
    MLE_EXCEPTION(succeed(), TestError);
    EXPECT_EQ("", ::testing::internal::GetCapturedStdout());
}

TEST(MlAssertTest, WarnReportsAndContinues) {
    ::testing::internal::CaptureStdout();
    MLE_WARN(fail());
    std::string out = ::testing::internal::GetCapturedStdout();
    EXPECT_NE(std::string::npos, out.find("fail() failed! rval = 0")) << out;
}

TEST(MlAssertDeathTest, FailedAssertAborts) {
    EXPECT_DEATH(assertFails(), "Assert Failure: .*1 == 2 failed!");
}

TEST(MlAssertDeathTest, FailedErrorAborts) {
    EXPECT_DEATH(errorFails(), "Error: .*failed! rval = 0");
}

TEST(MlAssertTest, ExceptionThrowsAPointerOnFailure) {
    ::testing::internal::CaptureStdout();
    std::unique_ptr<TestError> caught;
    try {
        MLE_EXCEPTION(fail(), TestError);
    } catch (TestError *error) {
        caught.reset(error);
    }
    std::string out = ::testing::internal::GetCapturedStdout();
    ASSERT_NE(nullptr, caught);
    EXPECT_EQ(0u, caught->value);
    EXPECT_NE(std::string::npos, out.find("TestError(0) thrown")) << out;
}
