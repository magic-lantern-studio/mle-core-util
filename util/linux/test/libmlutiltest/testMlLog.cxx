/**
 * @file testMlLog.cxx
 *
 * Unit tests for the logging API in mlLog.h.
 */

#include <stdlib.h>
#include <unistd.h>

#include <atomic>
#include <fstream>
#include <regex>
#include <string>
#include <thread>
#include <vector>

#include "gtest/gtest.h"

#include "mle/mlDebug.h"
#include "mle/mlLog.h"

#define LOG_FILE "MlLogTest.log"

// Each test starts with its own filter, an empty log file and no console.
class MlLogTest : public ::testing::Test {
  protected:
    void SetUp() override {
        unlink(LOG_FILE);
        setFilter("");
        mlLogSetConsole(FALSE);
        ASSERT_TRUE(mlLogSetFile(LOG_FILE));
    }

    void TearDown() override {
        mlLogSetFile(NULL);
        mlLogSetConsole(TRUE);
        mlDebugDelete(g_mlDebugMgr);
        g_mlDebugMgr = NULL;
        unlink(LOG_FILE);
    }

    void setFilter(const char *filter) {
        if (g_mlDebugMgr)
            mlDebugDelete(g_mlDebugMgr);
        setenv("MLE_TEST_FILTER", filter, 1);
        g_mlDebugMgr = mlDebugCreate("MLE_TEST_FILTER", "._bogus");
        unsetenv("MLE_TEST_FILTER");
    }

    std::vector<std::string> lines() {
        std::ifstream in(LOG_FILE);
        std::vector<std::string> result;
        for (std::string line; std::getline(in, line);)
            result.push_back(line);
        return result;
    }
};

TEST_F(MlLogTest, ErrorsAndWarningsNeedNoFilter) {
    MLE_LOG_ERROR("mlert", "code %d", 7);
    MLE_LOG_WARN(NULL, "no component");
    MLE_LOG_INFO("mlert", "dropped");
    MLE_LOG_DEBUG("mlert", "dropped");

    std::vector<std::string> log = lines();
    ASSERT_EQ(log.size(), 2u);
    const std::string time = "^\\d{4}-\\d\\d-\\d\\dT\\d\\d:\\d\\d:\\d\\d ";
    EXPECT_TRUE(std::regex_match(log[0],
        std::regex(time + "\\[ERROR\\] mlert: code 7$"))) << log[0];
    EXPECT_TRUE(std::regex_match(log[1],
        std::regex(time + "\\[WARN\\] no component$"))) << log[1];
}

TEST_F(MlLogTest, FilterSelectsInfoAndDebug) {
    setFilter("mlert.info, dwp.*");
    EXPECT_TRUE(mlLogEnabled(ML_LOG_INFO, "mlert"));
    EXPECT_FALSE(mlLogEnabled(ML_LOG_DEBUG, "mlert"));
    EXPECT_TRUE(mlLogEnabled(ML_LOG_INFO, "dwp"));
    EXPECT_TRUE(mlLogEnabled(ML_LOG_DEBUG, "dwp"));
    EXPECT_FALSE(mlLogEnabled(ML_LOG_INFO, "dpp"));
    // A message without a component is not enabled by a component's entry.
    EXPECT_FALSE(mlLogEnabled(ML_LOG_INFO, NULL));

    setFilter("debug");
    EXPECT_TRUE(mlLogEnabled(ML_LOG_DEBUG, "mlert"));
    EXPECT_TRUE(mlLogEnabled(ML_LOG_DEBUG, NULL));
    EXPECT_FALSE(mlLogEnabled(ML_LOG_INFO, "mlert"));

    MLE_LOG_DEBUG("mlert", "written");
    ASSERT_EQ(lines().size(), 1u);
    EXPECT_NE(lines()[0].find("[DEBUG] mlert: written"), std::string::npos);
}

TEST_F(MlLogTest, ConsoleCanBeTurnedOnAndOff) {
    ::testing::internal::CaptureStderr();
    MLE_LOG_ERROR("title", "quiet");
    mlLogSetConsole(TRUE);
    MLE_LOG_ERROR("title", "loud");
    std::string console = ::testing::internal::GetCapturedStderr();

    EXPECT_EQ(console.find("quiet"), std::string::npos);
    EXPECT_NE(console.find("[ERROR] title: loud\n"), std::string::npos);
}

TEST_F(MlLogTest, MessageIsOneBoundedLine) {
    MLE_LOG_ERROR("title", "two\nlines\r\n");
    std::string big(4 * BUFSIZ, 'a');
    MLE_LOG_ERROR("title", "%s", big.c_str());

    std::vector<std::string> log = lines();
    ASSERT_EQ(log.size(), 2u);
    EXPECT_NE(log[0].find("title: two lines  "), std::string::npos);
    EXPECT_LT(log[1].size(), static_cast<size_t>(BUFSIZ));
    EXPECT_GT(log[1].size(), static_cast<size_t>(BUFSIZ) / 2);
}

TEST_F(MlLogTest, BadFileKeepsTheCurrentOne) {
    EXPECT_FALSE(mlLogSetFile("no/such/directory/x.log"));
    MLE_LOG_ERROR("title", "still here");
    EXPECT_EQ(lines().size(), 1u);
}

TEST_F(MlLogTest, ThreadsDoNotMixOrLoseLines) {
    setFilter("title.info");
    std::atomic<bool> done{false};
    // Reopen the file while the others write to it.
    std::thread reopen([&done]() {
        while (!done)
            mlLogSetFile(LOG_FILE);
    });
    std::vector<std::thread> writers;
    for (int i = 0; i < 8; i++)
        writers.emplace_back([]() {
            for (int j = 0; j < 200; j++)
                MLE_LOG_INFO("title", "message %03d end", j);
        });
    for (auto &writer : writers)
        writer.join();
    done = true;
    reopen.join();

    std::vector<std::string> log = lines();
    ASSERT_EQ(log.size(), 1600u);
    const std::regex whole(".* \\[INFO\\] title: message \\d{3} end$");
    for (const std::string &line : log)
        ASSERT_TRUE(std::regex_match(line, whole)) << line;
}
