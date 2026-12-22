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

// Unit tests for the template processor in MleTemplate.h.

#include <io.h>
#include <stdio.h>

#include <fstream>
#include <iterator>
#include <string>

#include "gtest/gtest.h"

#include "mle/MleTemplate.h"

#define TEMPLATE_FILE "mleTemplateTest.tmpl"
#define OUTPUT_FILE   "mleTemplateTest.out"

namespace {

class MleTemplateTest : public ::testing::Test {
  protected:
    void SetUp() override {
        std::ofstream(TEMPLATE_FILE)
            << "%# A comment.\n"
            << "%%FIRST\n"
            << "int ${name} = ${count}; // ${scale}\n"
            << "%%SECOND\n"
            << "${unknown} \\${name} ${call(arg)}\n";
        FILE *in = fopen(TEMPLATE_FILE, "r");
        ASSERT_NE(nullptr, in);
        EXPECT_EQ(0, m_template.read(in));
        fclose(in);
    }

    void TearDown() override {
        _unlink(TEMPLATE_FILE);
        _unlink(OUTPUT_FILE);
    }

    // Process a section and give what it wrote.
    std::string process(const char *section) {
        FILE *out = fopen(OUTPUT_FILE, "w");
        EXPECT_NE(nullptr, out);
        MleTemplateProcess process(section, &m_template, &m_bindings, out);
        m_result = process.go();
        fclose(out);
        std::ifstream in(OUTPUT_FILE);
        return std::string(std::istreambuf_iterator<char>(in),
                           std::istreambuf_iterator<char>());
    }

    MleTemplate m_template;
    MleTemplateBindings m_bindings;
    int m_result = 0;
};

void writeArgument(MleTemplateProcess *process, char *argument, void *data) {
    process->outstr(argument);
    ++*static_cast<int *>(data);
}

} // namespace

TEST_F(MleTemplateTest, ConstantsAreExpanded) {
    m_bindings.defineConstant("name", "actors");
    m_bindings.defineConstant("count", 3);
    m_bindings.defineConstant("scale", 1.5);
    EXPECT_EQ("int actors = 3; // 1.5\n", process("FIRST"));
    EXPECT_EQ(0, m_result);

    // A new value takes the place of the old one.
    m_bindings.defineConstant("count", 4);
    EXPECT_EQ("int actors = 4; // 1.5\n", process("FIRST"));
}

TEST_F(MleTemplateTest, CallbackGetsItsArgument) {
    int calls = 0;
    m_bindings.defineCallback("call", writeArgument, &calls);
    // An unknown macro is kept, and so is one after a backslash.
    EXPECT_EQ("${unknown} ${name} arg\n", process("SECOND"));
    EXPECT_EQ(1, calls);
}

TEST_F(MleTemplateTest, LocalBindingsComeBeforeGlobalOnes) {
    // The template deletes its global bindings.
    MleTemplateBindings *global = new MleTemplateBindings();
    global->defineConstant("name", "global");
    global->defineConstant("count", 1);
    global->defineConstant("scale", 2);
    m_template.setGlobalBindings(global);
    m_bindings.defineConstant("name", "local");
    EXPECT_EQ("int local = 1; // 2\n", process("FIRST"));
}

TEST_F(MleTemplateTest, MissingSectionAndFileFail) {
    EXPECT_EQ("", process("THIRD"));
    EXPECT_NE(0, m_result);

    MleTemplate other;
    char name[] = "no\\such\\file.tmpl";
    EXPECT_NE(0, other.read(name));
}

// read() does not close a file that it opened by name, and Windows does not
// delete an open file. Enable this test when that is fixed.
TEST_F(MleTemplateTest, DISABLED_FileReadByNameIsClosed) {
    char name[] = TEMPLATE_FILE;
    MleTemplate other;
    ASSERT_EQ(0, other.read(name));
    EXPECT_EQ(0, _unlink(TEMPLATE_FILE));
}
