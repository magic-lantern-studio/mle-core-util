/**
 * @file testLog4cxx.cxx
 *
 * Unit tests for the log4cxx backend of the logging API in mlLog.h.
 */

#include <unistd.h>

#include <fstream>
#include <string>
#include <vector>

#include <log4cxx/logmanager.h>
#include <log4cxx/propertyconfigurator.h>

#include "gtest/gtest.h"

#include "mle/mlLog.h"

#define CONFIG_FILE "log4cxxTest.properties"
#define OUTPUT_FILE "log4cxxTest.log"

class Log4cxxTest : public ::testing::Test {
  protected:
    void SetUp() override {
        unlink(OUTPUT_FILE);
        log4cxx::LogManager::resetConfiguration();
    }

    void TearDown() override {
        log4cxx::LogManager::resetConfiguration();
        unlink(CONFIG_FILE);
        unlink(OUTPUT_FILE);
    }

    // Send everything from the given root level to OUTPUT_FILE.
    void configure(const std::string &extra) {
        std::ofstream(CONFIG_FILE)
            << "log4j.rootLogger=INFO, file\n"
            << "log4j.appender.file=org.apache.log4j.FileAppender\n"
            << "log4j.appender.file.File=" OUTPUT_FILE "\n"
            << "log4j.appender.file.layout=org.apache.log4j.PatternLayout\n"
            << "log4j.appender.file.layout.ConversionPattern=%p %c - %m%n\n"
            << extra;
        log4cxx::PropertyConfigurator::configure(CONFIG_FILE);
    }

    std::vector<std::string> lines() {
        std::ifstream in(OUTPUT_FILE);
        std::vector<std::string> result;
        for (std::string line; std::getline(in, line);)
            result.push_back(line);
        return result;
    }
};

TEST_F(Log4cxxTest, WithoutConfigurationTheBuiltInOutputIsUsed) {
    ::testing::internal::CaptureStderr();
    MLE_LOG_ERROR("title", "code %d", 7);
    MLE_LOG_INFO("title", "needs the filter");
    std::string console = ::testing::internal::GetCapturedStderr();

    EXPECT_NE(console.find("[ERROR] title: code 7\n"), std::string::npos);
    EXPECT_EQ(console.find("needs the filter"), std::string::npos);
}

TEST_F(Log4cxxTest, ConfiguredOutputGoesToLog4cxxOnly) {
    configure("");
    ::testing::internal::CaptureStderr();
    MLE_LOG_ERROR("title", "code %d", 7);
    MLE_LOG_WARN(NULL, "no component");
    MLE_LOG_INFO("title", "two\nlines");
    EXPECT_EQ(::testing::internal::GetCapturedStderr(), "");

    std::vector<std::string> log = lines();
    ASSERT_EQ(log.size(), 3u);
    EXPECT_EQ(log[0], "ERROR mle.title - code 7");
    EXPECT_EQ(log[1], "WARN mle - no component");
    EXPECT_EQ(log[2], "INFO mle.title - two lines");
}

TEST_F(Log4cxxTest, LoggerLevelsSelectMessages) {
    configure("log4j.logger.mle.quiet=ERROR\n"
              "log4j.logger.mle.verbose=DEBUG\n");
    EXPECT_TRUE(mlLogEnabled(ML_LOG_INFO, "title"));
    EXPECT_FALSE(mlLogEnabled(ML_LOG_DEBUG, "title"));
    EXPECT_FALSE(mlLogEnabled(ML_LOG_WARN, "quiet"));
    EXPECT_TRUE(mlLogEnabled(ML_LOG_ERROR, "quiet"));
    EXPECT_TRUE(mlLogEnabled(ML_LOG_DEBUG, "verbose"));

    MLE_LOG_WARN("quiet", "dropped");
    MLE_LOG_DEBUG("verbose", "written");
    std::vector<std::string> log = lines();
    ASSERT_EQ(log.size(), 1u);
    EXPECT_EQ(log[0], "DEBUG mle.verbose - written");
}

TEST_F(Log4cxxTest, MleLoggersCanBeTurnedOff) {
    configure("log4j.logger.mle=OFF\n");
    ::testing::internal::CaptureStderr();
    MLE_LOG_ERROR("title", "dropped");
    EXPECT_EQ(::testing::internal::GetCapturedStderr(), "");
    EXPECT_TRUE(lines().empty());
}
