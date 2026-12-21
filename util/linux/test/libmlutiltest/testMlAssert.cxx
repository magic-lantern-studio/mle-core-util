/**
 * @file testMlAssert.cxx
 *
 * Unit tests for the assertion macros in mlAssert.h.
 */

#include "gtest/gtest.h"

#include "mle/mlTypes.h"
#include "mle/mlAssert.h"

struct TestError {
    TestError(unsigned long) {}
};

static MlBoolean succeed() { return TRUE; }
static MlBoolean fail() { return FALSE; }

TEST(MlAssertTest, WarnAndErrorAcceptSuccess) {
    MLE_WARN(succeed());
    MLE_ERROR(succeed());
    MLE_EXCEPTION(succeed(), TestError);
}

TEST(MlAssertTest, ThrowExits) {
    EXPECT_EXIT(MLE_THROW(TestError(1)), ::testing::ExitedWithCode(255),
                "TestError\\(1\\) thrown at line");
}

TEST(MlAssertTest, ExceptionExitsOnFailure) {
    EXPECT_EXIT(MLE_EXCEPTION(fail(), TestError),
                ::testing::ExitedWithCode(255), "thrown at line");
}
