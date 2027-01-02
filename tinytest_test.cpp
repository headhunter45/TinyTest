/***************************************************************************************
 * @file tinytest.h        *
 *                                                                                     *
 * @brief Defines structs and functions for implementing TinyTest.        *
 * @copyright Copyright 2023 Tom Hicks <headhunter3@gmail.com>        * Licensed
 * under the MIT license see the LICENSE file for details.                    *
 ***************************************************************************************/

#include "tinytest.h"

#include <optional>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace {
using std::function;
using std::get;
using std::make_tuple;
using std::nullopt;
using std::ostringstream;
using std::string;
using std::tuple;
using std::vector;
using testing::Eq;
using testing::Ne;
using TinyTest::Coalesce;
using TinyTest::Compare;
using TinyTest::DefaultTestCompareFunction;
using TinyTest::DefaultTestConfigureFunction;
using TinyTest::ExecuteSuite;
using TinyTest::InterceptCout;
using TinyTest::MakeTest;
using TinyTest::MakeTestSuite;
using TinyTest::MaybeTestCompareFunction;
using TinyTest::MaybeTestConfigureFunction;
using TinyTest::PrintResults;
using TinyTest::TestResults;
using TinyTest::TestSuite;
using TinyTest::TestCase;

TEST(VectorCompare, ShouldPrintSizeMismatch) {
  ostringstream os;
  vector first = vector({1, 2, 3, 4});
  vector second = vector({1, 2, 3});
  Compare(os, first, second);
  EXPECT_THAT(os.str(), Eq("size mismatch expected: 4, actual: 3"));
}

TEST(VectorCompare, ShouldPrintVectorsDifferAtIndexZero) {
  ostringstream os;
  vector first = vector({1, 2, 3, 4});
  vector second = vector({0, 1, 2, 3});
  Compare(os, first, second);
  EXPECT_THAT(os.str(),
              Eq((string) "vectors differ at index 0, 1 != 0, expected: [ 1, "
                          "2, 3, 4 ], actual: [ 0, 1, 2, 3 ]"));
}

TEST(VectorCompare, ShouldPrintVectorsDifferAtEnd) {
  ostringstream os;
  vector first = vector({1, 2, 3, 4});
  vector second = vector({1, 2, 3, 0});
  Compare(os, first, second);
  EXPECT_THAT(os.str(), Eq("vectors differ at index 3, 4 != 0, expected: [ 1, "
                           "2, 3, 4 ], actual: [ 1, 2, 3, 0 ]"));
}

TEST(VectorCompare, ShouldPrintNothingWhenVectorsAreEqual) {
  ostringstream os;
  vector first = vector({1, 2, 3, 4});
  vector second = vector({1, 2, 3, 4});
  Compare(os, first, second);
  EXPECT_THAT(os.str(), Eq(""));
}

TEST(TestResults, ShouldConstructTheDefaultInstance) {
  TestResults actual;
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(0));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(0));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(0));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(0));
}

TEST(TestResults, ShouldCopyAnotherInstance) {
  TestResults original;
  original.Pass()
      .Skip()
      .Skip()
      .Fail()
      .Fail()
      .Fail()
      .Error()
      .Error()
      .Error()
      .Error();
  TestResults actual(original);
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(4));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(3));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(2));
  EXPECT_THAT(actual.Passed(), Eq(1));
  EXPECT_THAT(actual.Total(), Eq(6));
}

TEST(TestResults, ShouldCreateASpecificInstance) {
  TestResults actual(1, 2, 3, 4, 5, {"hello"}, {"first", "second"},
                     {"third", "fourth", "fifth"});
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(1));
  EXPECT_THAT(actual.Errors(), Eq(1));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(2));
  EXPECT_THAT(actual.Failed(), Eq(2));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(3));
  EXPECT_THAT(actual.Skipped(), Eq(4));
  EXPECT_THAT(actual.Passed(), Eq(3));
  EXPECT_THAT(actual.Total(), Eq(5));
}

TEST(TestResults, ShouldReportAnErrorWithoutAMessage) {
  TestResults actual;
  actual.Error();
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(1));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(0));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(0));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(0));
}

TEST(TestResults, ShouldReportAnErrorWithAMessage) {
  TestResults actual;
  actual.Error("my error message");
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(1));
  EXPECT_THAT(actual.ErrorMessages()[0], Eq("my error message"));
  EXPECT_THAT(actual.Errors(), Eq(1));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(0));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(0));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(0));
}

TEST(TestResults, ShouldReportAFailureWithoutAMessage) {
  TestResults actual;
  actual.Fail();
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(0));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(1));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(0));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(1));
}

TEST(TestResults, ShouldReportAFailureWithAMessage) {
  TestResults actual;
  actual.Fail("this test failed");
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(0));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(1));
  EXPECT_THAT(actual.FailureMessages()[0], Eq("this test failed"));
  EXPECT_THAT(actual.Failed(), Eq(1));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(0));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(1));
}

// You can't currently pass with a message.
TEST(TestResults, ShouldReportAPassWithoutAMessage) {
  TestResults actual;
  actual.Pass();
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(0));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(0));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(0));
  EXPECT_THAT(actual.Passed(), Eq(1));
  EXPECT_THAT(actual.Total(), Eq(1));
}

TEST(TestResults, ShouldReportASkipWithoutAMessage) {
  TestResults actual;
  actual.Skip();
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(0));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(0));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(1));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(1));
}

TEST(TestResults, ShouldReportASkipWithAMessage) {
  TestResults actual;
  actual.Skip("not ready yet");
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(actual.Errors(), Eq(0));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(0));
  EXPECT_THAT(actual.Failed(), Eq(0));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(1));
  EXPECT_THAT(actual.SkipMessages()[0], Eq("not ready yet"));
  EXPECT_THAT(actual.Skipped(), Eq(1));
  EXPECT_THAT(actual.Passed(), Eq(0));
  EXPECT_THAT(actual.Total(), Eq(1));
}

TEST(TestResults, ShouldGetACombinationOfTwoInstances) {
  const TestResults first = TestResults().Pass().Skip("S").Fail("F");
  const TestResults second =
      TestResults().Skip().Error("A").Error("B").Fail("D");
  const TestResults third = first + second;

  // Expect first was unchanged.
  EXPECT_THAT(first.ErrorMessages().size(), Eq(0));
  EXPECT_THAT(first.Errors(), Eq(0));
  EXPECT_THAT(first.FailureMessages().size(), Eq(1));
  EXPECT_THAT(first.FailureMessages()[0], Eq("F"));
  EXPECT_THAT(first.Failed(), Eq(1));
  EXPECT_THAT(first.SkipMessages().size(), Eq(1));
  EXPECT_THAT(first.SkipMessages()[0], Eq("S"));
  EXPECT_THAT(first.Skipped(), Eq(1));
  EXPECT_THAT(first.Passed(), Eq(1));
  EXPECT_THAT(first.Total(), Eq(3));

  // Expect second was unchanged
  EXPECT_THAT(second.ErrorMessages().size(), Eq(2));
  EXPECT_THAT(second.ErrorMessages()[0], Eq("A"));
  EXPECT_THAT(second.ErrorMessages()[1], Eq("B"));
  EXPECT_THAT(second.Errors(), Eq(2));
  EXPECT_THAT(second.FailureMessages().size(), Eq(1));
  EXPECT_THAT(second.FailureMessages()[0], Eq("D"));
  EXPECT_THAT(second.Failed(), Eq(1));
  EXPECT_THAT(second.SkipMessages().size(), Eq(0));
  EXPECT_THAT(second.Skipped(), Eq(1));
  EXPECT_THAT(second.Passed(), Eq(0));
  EXPECT_THAT(second.Total(), Eq(2));

  // Expect third was the combination of the two.
  EXPECT_THAT(third.ErrorMessages().size(), Eq(2));
  EXPECT_THAT(third.ErrorMessages()[0], Eq("A"));
  EXPECT_THAT(third.ErrorMessages()[1], Eq("B"));
  EXPECT_THAT(third.Errors(), Eq(2));
  EXPECT_THAT(third.FailureMessages().size(), Eq(2));
  EXPECT_THAT(third.FailureMessages()[0], Eq("F"));
  EXPECT_THAT(third.FailureMessages()[1], Eq("D"));
  EXPECT_THAT(third.Failed(), Eq(2));
  EXPECT_THAT(third.SkipMessages().size(), Eq(1));
  EXPECT_THAT(third.SkipMessages()[0], Eq("S"));
  EXPECT_THAT(third.Skipped(), Eq(2));
  EXPECT_THAT(third.Passed(), Eq(1));
  EXPECT_THAT(third.Total(), Eq(5));
}

TEST(TestResults, ShouldCombineAnotherInstanceIntoThisOne) {
  TestResults first = TestResults().Pass().Skip("S").Fail("F");
  const TestResults second =
      TestResults().Skip().Error("A").Error("B").Fail("D");
  first += second;

  // Expect second was unchanged
  EXPECT_THAT(second.ErrorMessages().size(), Eq(2));
  EXPECT_THAT(second.ErrorMessages()[0], Eq("A"));
  EXPECT_THAT(second.ErrorMessages()[1], Eq("B"));
  EXPECT_THAT(second.Errors(), Eq(2));
  EXPECT_THAT(second.FailureMessages().size(), Eq(1));
  EXPECT_THAT(second.FailureMessages()[0], Eq("D"));
  EXPECT_THAT(second.Failed(), Eq(1));
  EXPECT_THAT(second.SkipMessages().size(), Eq(0));
  EXPECT_THAT(second.Skipped(), Eq(1));
  EXPECT_THAT(second.Passed(), Eq(0));
  EXPECT_THAT(second.Total(), Eq(2));

  // Expect first is the combination of the two.
  EXPECT_THAT(first.ErrorMessages().size(), Eq(2));
  EXPECT_THAT(first.ErrorMessages()[0], Eq("A"));
  EXPECT_THAT(first.ErrorMessages()[1], Eq("B"));
  EXPECT_THAT(first.Errors(), Eq(2));
  EXPECT_THAT(first.FailureMessages().size(), Eq(2));
  EXPECT_THAT(first.FailureMessages()[0], Eq("F"));
  EXPECT_THAT(first.FailureMessages()[1], Eq("D"));
  EXPECT_THAT(first.Failed(), Eq(2));
  EXPECT_THAT(first.SkipMessages().size(), Eq(1));
  EXPECT_THAT(first.SkipMessages()[0], Eq("S"));
  EXPECT_THAT(first.Skipped(), Eq(2));
  EXPECT_THAT(first.Passed(), Eq(1));
  EXPECT_THAT(first.Total(), Eq(5));
}

TEST(TestResults, ShouldCombineAnInstanceWithItself) {
  TestResults actual =
      TestResults().Pass().Fail("A").Fail("B").Skip().Error("Bad").Skip();
  actual += actual;
  EXPECT_THAT(actual.ErrorMessages().size(), Eq(2));
  EXPECT_THAT(actual.ErrorMessages().at(0), Eq("Bad"));
  EXPECT_THAT(actual.ErrorMessages().at(1), Eq("Bad"));
  EXPECT_THAT(actual.Errors(), Eq(2));
  EXPECT_THAT(actual.FailureMessages().size(), Eq(4));
  EXPECT_THAT(actual.FailureMessages().at(0), Eq("A"));
  EXPECT_THAT(actual.FailureMessages().at(1), Eq("B"));
  EXPECT_THAT(actual.FailureMessages().at(2), Eq("A"));
  EXPECT_THAT(actual.FailureMessages().at(3), Eq("B"));
  EXPECT_THAT(actual.Failed(), Eq(4));
  EXPECT_THAT(actual.SkipMessages().size(), Eq(0));
  EXPECT_THAT(actual.Skipped(), Eq(4));
  EXPECT_THAT(actual.Passed(), Eq(2));
  EXPECT_THAT(actual.Total(), Eq(10));
}

TEST(DefaultTestCompareFunction, ShouldBeNullOpt) {
  auto actual = DefaultTestCompareFunction<int>();
  EXPECT_THAT(actual, Eq(nullopt));
}

TEST(DefaultTestConfigureFunction, ShouldBeNullOpt) {
  auto actual = DefaultTestConfigureFunction();
  EXPECT_THAT(actual, Eq(nullopt));
}

// Test that TestCase makes the right kind of test.
TEST(TestCase, ShouldDoTheThing) {
  TestCase<int, string, int, const char *> test = {
      (string) "ASDF",
      0,
      {(string) "first", 2, "third"},
      (MaybeTestCompareFunction<int>)nullopt,
      (MaybeTestConfigureFunction)nullopt,
      (MaybeTestConfigureFunction)nullopt,
      true,
  };
  tuple arguments = test.inputs;
  EXPECT_THAT(test.name, Eq("ASDF"));
  EXPECT_THAT(test.expected, Eq(0));
  // Compare the text: equal string literals can have different addresses.
  using Inputs = tuple<string, int, string>;
  EXPECT_THAT(Inputs(test.inputs), Eq(Inputs("first", 2, "third")));
  EXPECT_THAT(test.compare, Eq(nullopt));
  EXPECT_THAT(test.before_each, Eq(nullopt));
  EXPECT_THAT(test.after_each, Eq(nullopt));
  EXPECT_THAT(test.is_enabled, Eq(true));
}

TEST(TestCase, ShouldCoerceValuesToTheCorrectTypes) {
  TestCase<int, string, int, const char *> test = {
      "A", 0, {"B", 1, "C"}, nullopt, nullopt, nullopt, true,
  };
  tuple arguments = test.inputs;
  EXPECT_THAT(test.name, Eq((string) "A"));
  EXPECT_THAT(test.expected, Eq(0));
  // Compare the text: equal string literals can have different addresses.
  using Inputs = tuple<string, int, string>;
  EXPECT_THAT(Inputs(test.inputs), Eq(Inputs("B", 1, "C")));
  EXPECT_THAT(test.compare, Eq(nullopt));
  EXPECT_THAT(test.before_each, Eq(nullopt));
  EXPECT_THAT(test.after_each, Eq(nullopt));
  EXPECT_THAT(test.is_enabled, Eq(true));
}

TEST(MakeTest, ShouldMakeTests) {
  MaybeTestCompareFunction<string> test_Compare =
      [](const string &left, const string &right) -> bool { return false; };
  MaybeTestConfigureFunction after_each = []() {};
  MaybeTestConfigureFunction before_each = []() {};

  auto first = MakeTest((string) "A Test", (string) "A",
                         make_tuple((string) "ABCDEFG", static_cast<size_t>(0)),
                         test_Compare, before_each, after_each, false);

  TestCase<string, string, size_t> second = MakeTest<string, string, size_t>(
      "Another Test", "B",
      make_tuple((string) "ABCDEF", static_cast<size_t>(1)));
  TestCase<string, string, size_t> third = first;

  EXPECT_THAT(first.name, Eq("A Test"));
  EXPECT_THAT(second.name, Eq("Another Test"));
  EXPECT_THAT(third.name, Eq("A Test"));

  EXPECT_THAT(first.expected, Eq("A"));
  EXPECT_THAT(second.expected, Eq("B"));
  EXPECT_THAT(third.expected, Eq("A"));

  EXPECT_THAT(first.inputs,
              Eq(make_tuple((string) "ABCDEFG", static_cast<size_t>(0))));
  EXPECT_THAT(second.inputs,
              Eq(make_tuple((string) "ABCDEF", static_cast<size_t>(1))));
  EXPECT_THAT(third.inputs,
              Eq(make_tuple((string) "ABCDEFG", static_cast<size_t>(0))));

  // TODO: We can only test Eq(nullopt) or not.
  EXPECT_THAT(first.compare, Ne(nullopt));
  EXPECT_THAT(second.compare, Eq(nullopt));
  EXPECT_THAT(third.compare, Ne(nullopt));

  EXPECT_THAT(first.before_each, Ne(nullopt));
  EXPECT_THAT(second.before_each, Eq(nullopt));
  EXPECT_THAT(third.before_each, Ne(nullopt));

  EXPECT_THAT(first.after_each, Ne(nullopt));
  EXPECT_THAT(second.after_each, Eq(nullopt));
  EXPECT_THAT(third.after_each, Ne(nullopt));

  EXPECT_THAT(first.is_enabled, Eq(false));
  EXPECT_THAT(second.is_enabled, Eq(true));
  EXPECT_THAT(third.is_enabled, Eq(false));

  // TODO: Create make_inputs<string, int> and TestInputParams to reduce the
  // amount of type casting in these lines.
}

TEST(MakeTest, ShouldAllowOmittingTheEmptyInputTuple) {
  auto test = MakeTest("No parameters", 42);
  EXPECT_THAT(test.name, Eq("No parameters"));
  EXPECT_THAT(test.expected, Eq(42));
  EXPECT_THAT(test.inputs, Eq(make_tuple()));
  EXPECT_THAT(test.compare, Eq(nullopt));
  EXPECT_THAT(test.before_each, Eq(nullopt));
  EXPECT_THAT(test.after_each, Eq(nullopt));
  EXPECT_THAT(test.is_enabled, Eq(true));
  auto explicitly_empty = MakeTest("No parameters", 42, make_tuple());
  EXPECT_THAT(explicitly_empty.inputs, Eq(test.inputs));
}

TEST(MakeTest, ShouldRunTestsWithoutInputParameters) {
  int calls = 0;
  function<int()> f = [&calls]() {
    ++calls;
    return 42;
  };
  auto results = ExecuteSuite("No params", f, {MakeTest("Answer", 42)});
  EXPECT_THAT(calls, Eq(1));
  EXPECT_THAT(results.Passed(), Eq(1));
  EXPECT_THAT(results.Failed(), Eq(0));
  EXPECT_THAT(results.Errors(), Eq(0));
}

TEST(TestCase, ShouldHaveDefaultsForEverythingOptional) {
  TestCase<int, int> test = {"Name", 1, {2}};
  EXPECT_THAT(test.compare, Eq(nullopt));
  EXPECT_THAT(test.before_each, Eq(nullopt));
  EXPECT_THAT(test.after_each, Eq(nullopt));
  EXPECT_THAT(test.is_enabled, Eq(true));
}

const string &ReturnSameString(const string &text) { return text; }

TEST(TestCase, ShouldTestFunctionsThatUseReferences) {
  ostringstream os;
  auto saved_buffer = std::cout.rdbuf(os.rdbuf());
  const string expected = "text";
  const string name = "const reference";
  const string &expected_reference = expected;
  auto results = ExecuteSuite(
      MakeTestSuite("References", ReturnSameString,
                    {MakeTest(name, expected_reference, make_tuple(expected)),
                     MakeTest(name, expected, make_tuple(string("other")))}));
  std::cout.rdbuf(saved_buffer);
  EXPECT_THAT(results.Passed(), Eq(1));
  EXPECT_THAT(results.Failed(), Eq(1));
}

TEST(TestSuite, ShouldRunWhenMadeByHand) {
  ostringstream os;
  auto saved_buffer = std::cout.rdbuf(os.rdbuf());
  string calls;
  TestSuite<int, int> suite = {
      "By hand",
      [&calls](int value) {
        calls += 't';
        return value + 1;
      },
      {{"first", 2, {1}}, {"second", 3, {2}}, {"disabled", 0, {0}}}};
  suite.before_all = [&calls]() { calls += '<'; };
  suite.after_all = [&calls]() { calls += '>'; };
  suite.tests[0].before_each = [&calls]() { calls += '('; };
  suite.tests[0].after_each = [&calls]() { calls += ')'; };
  suite.tests[1].compare = [](const int &, const int &) { return false; };
  suite.tests[2].is_enabled = false;
  auto results = ExecuteSuite(suite);
  suite.is_enabled = false;
  auto disabled_results = ExecuteSuite(suite);
  std::cout.rdbuf(saved_buffer);

  EXPECT_THAT(calls, Eq("<(t)t>"));
  EXPECT_THAT(results.Passed(), Eq(1));
  EXPECT_THAT(results.Failed(), Eq(1));
  EXPECT_THAT(results.Skipped(), Eq(1));
  EXPECT_THAT(disabled_results.Skipped(), Eq(3));
}

TEST(TestSuite, ShouldCoerceValuesToTheCorrectTypes) {
  auto fnToTest = [](const string &text, size_t position) -> string {
    if (position < text.size()) {
      return &text.at(position);
    }
    return "";
  };
  MaybeTestCompareFunction<string> test_Compare =
      [](const string &left, const string &right) -> bool { return false; };
  MaybeTestCompareFunction<string> suite_Compare =
      [](const string &left, const string &right) -> bool { return true; };
  MaybeTestConfigureFunction after_all = []() {};
  MaybeTestConfigureFunction after_each = []() {};
  MaybeTestConfigureFunction before_all = []() {};
  MaybeTestConfigureFunction before_each = []() {};
  TestCase<string, string, size_t> test_run = MakeTest<string, string, size_t>(
      "Test Name", "Expected",
      make_tuple((string) "text", static_cast<size_t>(0)), test_Compare,
      before_each, after_each, false);
  auto test_runs = {test_run};
  TestSuite<string, string, size_t> first = {
      "Suite Name", fnToTest,  test_runs, suite_Compare,
      before_all,   after_all, true,
  };
  EXPECT_THAT(first.name, Eq("Suite Name"));
  // EXPECT_THAT(first.function_to_test, Eq(fnToTest));
  EXPECT_THAT(first.tests.size(), Eq(1));
  EXPECT_THAT(first.compare, Ne(nullopt));
  EXPECT_THAT(first.before_all, Ne(nullopt));
  EXPECT_THAT(first.after_all, Ne(nullopt));
  EXPECT_THAT(first.is_enabled, Eq(true));

  auto test_data = *first.tests.begin();
  EXPECT_THAT(test_data.name, Eq("Test Name"));
  EXPECT_THAT(test_data.expected, Eq("Expected"));
  // Item 2 is checked below as inputs.
  EXPECT_THAT(test_data.compare, Ne(nullopt));
  EXPECT_THAT(test_data.before_each, Ne(nullopt));
  EXPECT_THAT(test_data.after_each, Ne(nullopt));
  EXPECT_THAT(test_data.is_enabled, Eq(false));

  auto inputs = test_data.inputs;
  EXPECT_THAT(get<0>(inputs), Eq("text"));
  EXPECT_THAT(get<1>(inputs), Eq(0));
}

TEST(MakeTestSuite, ShouldMakeATestSuiteWithAVectorOfTestRuns) {
  auto fnToTest = [](const string &text, size_t position) -> string {
    if (position < text.size()) {
      return &text.at(position);
    }
    return "";
  };
  MaybeTestCompareFunction<string> suite_Compare =
      [](const string &left, const string &right) -> bool { return true; };
  MaybeTestConfigureFunction after_all = []() {};
  MaybeTestConfigureFunction before_all = []() {};

  // Create the test directly with explicit nullopt values
  TestCase<string, string, size_t> test_run = {
      "Test Name",
      "Expected",
      {string("text"), static_cast<size_t>(0)},
      std::nullopt, // compare
      std::nullopt, // before_each
      std::nullopt, // after_each
      false // is_enabled
  };

  // Create a vector of test runs instead of an initializer list
  std::vector<TestCase<string, string, size_t>> test_runs;
  test_runs.push_back(test_run);

  // Use the vector-based MakeTestSuite overload
  TinyTest::VectorTestSuite<string, string, size_t> first =
      MakeTestSuite("Suite Name", fnToTest, test_runs, suite_Compare,
                    before_all, after_all, false);

  EXPECT_THAT(first.name, Eq("Suite Name"));
  // EXPECT_THAT(first.function_to_test, Eq(fnToTest));
  EXPECT_THAT(first.tests.size(), Eq(1));
  EXPECT_THAT(first.compare, Ne(nullopt));
  EXPECT_THAT(first.before_all, Ne(nullopt));
  EXPECT_THAT(first.after_all, Ne(nullopt));
  EXPECT_THAT(first.is_enabled, Eq(false));

  auto test_data =
      first.tests[0]; // Access vector element instead of using begin()
  EXPECT_THAT(test_data.name, Eq("Test Name"));
  EXPECT_THAT(test_data.expected, Eq("Expected"));
  // Item 2 is checked below as inputs.
  EXPECT_THAT(test_data.compare.has_value(), Eq(false));
  EXPECT_THAT(test_data.before_each.has_value(), Eq(false));
  EXPECT_THAT(test_data.after_each.has_value(), Eq(false));
  EXPECT_THAT(test_data.is_enabled, Eq(false));

  auto inputs = test_data.inputs;
  EXPECT_THAT(get<0>(inputs), Eq("text"));
  EXPECT_THAT(get<1>(inputs), Eq(0));
}

TEST(MakeTestSuite, ShouldMakeATestSuiteWithAnInitializerListOfTestRuns) {
  auto fnToTest = [](const string &text, size_t position) -> string {
    if (position < text.size()) {
      return &text.at(position);
    }
    return "";
  };
  MaybeTestCompareFunction<string> test_Compare =
      [](const string &left, const string &right) -> bool { return false; };
  MaybeTestCompareFunction<string> suite_Compare =
      [](const string &left, const string &right) -> bool { return true; };
  MaybeTestConfigureFunction after_all = []() {};
  MaybeTestConfigureFunction after_each = []() {};
  MaybeTestConfigureFunction before_all = []() {};
  MaybeTestConfigureFunction before_each = []() {};
  TestCase<string, string, size_t> test_run = MakeTest<string, string, size_t>(
      "Test Name", "Expected",
      make_tuple((string) "text", static_cast<size_t>(0)), test_Compare,
      before_each, after_each, false);

  // Keep using the initializer_list version to test both implementations
  auto test_runs = {test_run};
  TestSuite<string, string, size_t> first =
      MakeTestSuite("Suite Two", fnToTest, test_runs, suite_Compare, before_all,
                    after_all, true);

  EXPECT_THAT(first.name, Eq("Suite Two"));
  // EXPECT_THAT(first.function_to_test, Eq(fnToTest));
  EXPECT_THAT(first.tests.size(), Eq(1));
  EXPECT_THAT(first.compare.has_value(), Eq(true));
  EXPECT_THAT(first.before_all.has_value(), Eq(true));
  EXPECT_THAT(first.after_all.has_value(), Eq(true));
  EXPECT_THAT(first.is_enabled, Eq(true));

  auto test_data = *first.tests.begin();
  EXPECT_THAT(test_data.name, Eq("Test Name"));
  EXPECT_THAT(test_data.expected, Eq("Expected"));
  // Item 2 is checked below as inputs.
  EXPECT_THAT(test_data.compare, Ne(nullopt));
  EXPECT_THAT(test_data.before_each, Ne(nullopt));
  EXPECT_THAT(test_data.after_each, Ne(nullopt));
  EXPECT_THAT(test_data.is_enabled, Eq(false));

  auto inputs = test_data.inputs;
  EXPECT_THAT(get<0>(inputs), Eq("text"));
  EXPECT_THAT(get<1>(inputs), Eq(0));
}

TEST(MakeTestSuite, ShouldMakeATestSuiteWithCleanupHandler) {
  auto fnToTest = [](const string &text, size_t position) -> string {
    if (position < text.size()) {
      return &text.at(position);
    }
    return "";
  };
  MaybeTestCompareFunction<string> suite_Compare =
      [](const string &left, const string &right) -> bool { return true; };
  bool cleanup_called = false;
  MaybeTestConfigureFunction after_all = [&cleanup_called]() {
    cleanup_called = true;
  };
  MaybeTestConfigureFunction before_all = []() {};

  // Create the test directly with explicit nullopt values
  TestCase<string, string, size_t> test_run = {
      "Test Name",
      "Expected",
      {string("text"), static_cast<size_t>(0)},
      std::nullopt, // compare
      std::nullopt, // before_each
      std::nullopt, // after_each
      false // is_enabled
  };

  // Create a vector of test runs
  std::vector<TestCase<string, string, size_t>> test_runs;
  test_runs.push_back(test_run);

  // Use the vector-based MakeTestSuite overload
  TinyTest::VectorTestSuite<string, string, size_t> suite =
      MakeTestSuite("Suite With Cleanup", fnToTest, test_runs, suite_Compare,
                    before_all, after_all, true);

  EXPECT_THAT(suite.name, Eq("Suite With Cleanup"));
  EXPECT_THAT(suite.tests.size(), Eq(1));
  EXPECT_THAT(suite.compare, Ne(nullopt));
  EXPECT_THAT(suite.before_all, Ne(nullopt));
  EXPECT_THAT(suite.after_all, Ne(nullopt));
  EXPECT_THAT(suite.is_enabled, Eq(true));

  // Execute the suite to test the cleanup handler
  auto results = ExecuteSuite(suite);
  EXPECT_THAT(cleanup_called, Eq(true));
  EXPECT_THAT(results.Skipped(), Eq(1));
}

TEST(PrintResults, ShouldDoTheThing) {
  TestResults results;
  results.Error()
      .Fail()
      .Fail()
      .Skip()
      .Skip()
      .Skip()
      .Pass()
      .Pass()
      .Pass()
      .Pass()
      .Pass()
      .Skip("skip with a message")
      .Fail("fail with a message")
      .Error("error with a message");
  ostringstream os;
  PrintResults(os, results);
  EXPECT_THAT(os.str(), Eq(R"test(Skipped:
🚧Skipped: skip with a message
Failures:
❌FAILED: fail with a message
Errors:
🔥ERROR: error with a message
Total tests: 12
Passed:      5 ✅
Failed:      3 ❌
Skipped:     4 🚧
Errors:      2 🔥
)test"));
}

TEST(Coalesce, ShouldCombineTwoNulls) {
  MaybeTestConfigureFunction fn1 = nullopt;
  MaybeTestConfigureFunction fn2 = nullopt;
  MaybeTestConfigureFunction actual = Coalesce(fn1, fn2);
  EXPECT_THAT(actual, Eq(nullopt));
  EXPECT_THAT(actual.has_value(), Eq(false));
}

TEST(Coalesce, ShouldCombineAFunctionWithANull) {
  bool this_starts_false;
  MaybeTestConfigureFunction fn1 = [&this_starts_false]() {
    this_starts_false = true;
  };
  MaybeTestConfigureFunction fn2 = nullopt;
  MaybeTestConfigureFunction actual = Coalesce(fn1, fn2);
  EXPECT_THAT(actual, Ne(nullopt));
  EXPECT_THAT(actual.has_value(), Eq(true));
  actual.value()();
  EXPECT_THAT(this_starts_false, true);
}

TEST(Coalesce, ShouldCombineANullWithAFunction) {
  bool this_starts_false;
  MaybeTestConfigureFunction fn1 = nullopt;
  MaybeTestConfigureFunction fn2 = [&this_starts_false]() {
    this_starts_false = true;
  };
  MaybeTestConfigureFunction actual = Coalesce(fn1, fn2);
  EXPECT_THAT(actual, Ne(nullopt));
  EXPECT_THAT(actual.has_value(), Eq(true));
  actual.value()();
  EXPECT_THAT(this_starts_false, true);
}

TEST(Coalesce, ShouldCombineTwoFunctions) {
  bool red_flag = false;
  bool blue_flag = false;
  MaybeTestConfigureFunction fn1 = [&red_flag]() { red_flag = true; };
  MaybeTestConfigureFunction fn2 = [&blue_flag]() { blue_flag = true; };
  MaybeTestConfigureFunction actual = Coalesce(fn1, fn2);
  EXPECT_THAT(actual, Ne(nullopt));
  EXPECT_THAT(actual.has_value(), Eq(true));
  actual.value()();
  EXPECT_THAT(red_flag, Eq(true));
  EXPECT_THAT(blue_flag, Eq(true));
}

TEST(Coalesce, ShouldExecuteInTheCorrectOrder) {
  vector<string> lines;
  MaybeTestConfigureFunction fn1 = [&lines]() { lines.push_back("Line 1"); };
  MaybeTestConfigureFunction fn2 = [&lines]() { lines.push_back("Line 2"); };
  MaybeTestConfigureFunction actual = Coalesce(fn1, fn2);
  EXPECT_THAT(actual, Ne(nullopt));
  EXPECT_THAT(actual.has_value(), Eq(true));
  actual.value()();
  EXPECT_THAT(lines.size(), Eq(2));
  EXPECT_THAT(lines.at(0), Eq("Line 1"));
  EXPECT_THAT(lines.at(1), Eq("Line 2"));
}

TEST(ExecuteSuiteWithParams, ShouldNotExecuteADisabledSuite) {
  bool suite_Compare_called = false;
  MaybeTestCompareFunction<bool> suite_Compare =
      [&suite_Compare_called](bool left, bool right) {
        suite_Compare_called = true;
        return left == right;
      };
  bool before_all_called = false;
  MaybeTestConfigureFunction before_all = [&before_all_called]() {
    before_all_called = true;
  };
  bool after_all_called = false;
  MaybeTestConfigureFunction after_all = [&after_all_called]() {
    after_all_called = true;
  };
  bool test_Compare_called = false;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_called](bool left, bool right) {
        test_Compare_called = true;
        return left == right;
      };
  bool before_each_called = false;
  MaybeTestConfigureFunction before_each = [&before_each_called]() {
    before_each_called = true;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  bool test_function_called = false;
  function<bool()> test_function = [&test_function_called]() {
    test_function_called = true;
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, true),
                 },
                 suite_Compare, before_all, after_all, false);
  };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output,
              Eq(R"test(🚧Skipping suite: My Suite because it is disabled.
  🚧Skipping Test: Test Name because the suite is disabled.
)test"));
  EXPECT_THAT(test_function_called, Eq(false));
  EXPECT_THAT(suite_Compare_called, Eq(false));
  EXPECT_THAT(before_all_called, Eq(false));
  EXPECT_THAT(after_all_called, Eq(false));
  EXPECT_THAT(test_Compare_called, Eq(false));
  EXPECT_THAT(before_each_called, Eq(false));
  EXPECT_THAT(after_each_call_count, Eq(0));
}

TEST(ExecuteSuiteWithParams, ShouldNotExecuteASuiteWithNoTests) {
  bool suite_Compare_called = false;
  MaybeTestCompareFunction<bool> suite_Compare =
      [&suite_Compare_called](bool left, bool right) {
        suite_Compare_called = true;
        return left == right;
      };
  bool before_all_called = false;
  MaybeTestConfigureFunction before_all = [&before_all_called]() {
    before_all_called = true;
  };
  bool after_all_called = false;
  MaybeTestConfigureFunction after_all = [&after_all_called]() {
    after_all_called = true;
  };
  bool test_Compare_called = false;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_called](bool left, bool right) {
        test_Compare_called = true;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  bool test_function_called = false;
  function<bool()> test_function = [&test_function_called]() {
    test_function_called = true;
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function, {}, suite_Compare, before_all,
                 after_all, true);
  };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq("🚧Skipping suite: My Suite because it is empty.\n"));
  EXPECT_THAT(test_function_called, Eq(false));
  EXPECT_THAT(suite_Compare_called, Eq(false));
  EXPECT_THAT(before_all_called, Eq(false));
  EXPECT_THAT(after_all_called, Eq(false));
  EXPECT_THAT(test_Compare_called, Eq(false));
  EXPECT_THAT(before_each_call_count, Eq(0));
  EXPECT_THAT(after_each_call_count, Eq(0));
}

TEST(ExecuteSuiteWithParams, ShouldExecuteASuiteWithASinglePass) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return left == right;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, true),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    ✅PASSED
  Ending Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithParams, ShouldExecuteASuiteWithASingleFailure) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return left == right;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", false, make_tuple(), test_Compare,
                              before_each, after_each, true),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    ❌FAILED: expected: 0, actual: 1
  Ending Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithParams, ShouldExecuteASuiteWithASingleSkip) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return left == right;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, false),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  🚧Skipping Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(0));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(0));
  EXPECT_THAT(before_each_call_count, Eq(0));
  EXPECT_THAT(after_each_call_count, Eq(0));
}

TEST(ExecuteSuiteWithParams,
     ShouldExecuteASuiteWithASinglePassAndADisabledTest) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return left == right;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, true),
                     MakeTest("Second Test", false, make_tuple(), test_Compare,
                              before_each, after_each, false),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    ✅PASSED
  Ending Test: Test Name
  🚧Skipping Test: Second Test
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithParams, ShouldCatchAnExceptionThrownByATest) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return left == right;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return true;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    throw std::runtime_error("Something broke");
    return true;
  };

  // Create a test run
  auto test_run = MakeTest("Test Name", true, make_tuple(), test_Compare,
                           before_each, after_each, true);

  // Create a vector of test runs
  std::vector<TestCase<bool>> test_runs;
  test_runs.push_back(test_run);

  // Use the vector-based MakeTestSuite overload
  auto suite = MakeTestSuite("My Suite", test_function, test_runs,
                             suite_Compare, before_all, after_all, true);

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&suite]() { ExecuteSuite(suite); };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    🔥ERROR: Caught exception "Something broke".
    ❌FAILED: expected: 1, actual: 0
  Ending Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithParams, ShouldCatchAStringThrownByATest) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return true;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    throw((string) "burp");
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, true),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  // string output = "";
  // EXPECT_THROW((output = InterceptCout(wrapper)), std::exception);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    🔥ERROR: Caught string "burp".
    ❌FAILED: expected: 1, actual: 0
  Ending Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithParams, ShouldCatchACStringThrownByATest) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return true;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    throw "burp";
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, true),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  // string output = "";
  // EXPECT_THROW((output = InterceptCout(wrapper)), std::exception);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    🔥ERROR: Caught c-string "burp".
    ❌FAILED: expected: 1, actual: 0
  Ending Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithParams, ShouldCatchSomethingElseThrownByATest) {
  int suite_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> suite_Compare = [&](bool left, bool right) {
    suite_Compare_call_count++;
    return true;
  };
  int before_all_call_count = 0;
  MaybeTestConfigureFunction before_all = [&]() { before_all_call_count++; };
  int after_all_call_count = 0;
  MaybeTestConfigureFunction after_all = [&]() { after_all_call_count++; };
  int test_Compare_call_count = 0;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_call_count](bool left, bool right) {
        test_Compare_call_count++;
        return left == right;
      };
  int before_each_call_count = 0;
  MaybeTestConfigureFunction before_each = [&before_each_call_count]() {
    before_each_call_count++;
  };
  int after_each_call_count = 0;
  MaybeTestConfigureFunction after_each = [&after_each_call_count]() {
    after_each_call_count++;
  };
  int test_function_call_count = 0;
  function<bool()> test_function = [&test_function_call_count]() {
    test_function_call_count++;
    throw(42);
    return true;
  };

  // TODO: Remove this wrapper function once InterceptCout works properly with
  // parameters.
  function<void()> wrapper = [&]() {
    ExecuteSuite("My Suite", test_function,
                 {
                     MakeTest("Test Name", true, make_tuple(), test_Compare,
                              before_each, after_each, true),
                 },
                 suite_Compare, before_all, after_all, true);
  };

  string output = InterceptCout(wrapper);
  // string output = "";
  // EXPECT_THROW((output = InterceptCout(wrapper)), std::exception);
  EXPECT_THAT(output, Eq(
                          R"test(🚀Beginning Suite: My Suite
  Beginning Test: Test Name
    🔥ERROR: Caught something that is neither an std::exception nor an std::string.
    ❌FAILED: expected: 1, actual: 0
  Ending Test: Test Name
Ending Suite: My Suite
)test"));
  EXPECT_THAT(test_function_call_count, Eq(1));
  EXPECT_THAT(suite_Compare_call_count, Eq(0));
  EXPECT_THAT(before_all_call_count, Eq(1));
  EXPECT_THAT(after_all_call_count, Eq(1));
  EXPECT_THAT(test_Compare_call_count, Eq(1));
  EXPECT_THAT(before_each_call_count, Eq(1));
  EXPECT_THAT(after_each_call_count, Eq(1));
}

TEST(ExecuteSuiteWithTuple, ShouldNotExecuteADisabledSuite) {
  bool suite_Compare_called = false;
  MaybeTestCompareFunction<bool> suite_Compare =
      [&suite_Compare_called](bool left, bool right) {
        suite_Compare_called = true;
        return left == right;
      };
  bool before_all_called = false;
  MaybeTestConfigureFunction before_all = [&before_all_called]() {
    before_all_called = true;
  };
  bool after_all_called = false;
  MaybeTestConfigureFunction after_all = [&after_all_called]() {
    after_all_called = true;
  };
  bool test_Compare_called = false;
  MaybeTestCompareFunction<bool> test_Compare =
      [&test_Compare_called](bool left, bool right) {
        test_Compare_called = true;
        return left == right;
      };
  bool before_each_called = false;
  MaybeTestConfigureFunction before_each = [&before_each_called]() {
    before_each_called = true;
  };
  bool after_each_called = false;
  MaybeTestConfigureFunction after_each = [&after_each_called]() {
    after_each_called = true;
  };
  bool test_function_called = false;
  function<bool()> test_function = [&test_function_called]() {
    test_function_called = true;
    return true;
  };
  TestSuite<bool> test_suite = MakeTestSuite(
      "My Suite", []() { return true; },
      {
          MakeTest("Test Name", true, make_tuple(), test_Compare, before_each,
                   after_each, true),
      },
      suite_Compare, before_all, after_all, false);
  function<void()> wrapper = [&test_suite]() { ExecuteSuite(test_suite); };

  string output = InterceptCout(wrapper);
  EXPECT_THAT(output, Eq("🚧Skipping suite: My Suite because it is disabled.\n "
                         " 🚧Skipping Test: Test Name because the suite "
                         "is disabled.\n"));
  EXPECT_THAT(test_function_called, Eq(false));
  EXPECT_THAT(suite_Compare_called, Eq(false));
  EXPECT_THAT(before_all_called, Eq(false));
  EXPECT_THAT(after_all_called, Eq(false));
  EXPECT_THAT(test_Compare_called, Eq(false));
  EXPECT_THAT(before_each_called, Eq(false));
  EXPECT_THAT(after_each_called, Eq(false));
}

// TODO: Add tests for ExecuteSuite with tuple.
/*
For each ExecuteSuite variant.
- Should not execute a disabled suite.
* Should execute a suite with no tests.
* Should execute a suite with a single pass.
* Should execute a suite with a single fail.
* Should execute a suite with a single skip/disabled test.
* Should execute a suite with a pass and a disabled test.
* Should catch an exception thrown by a test and record it as an error.
* Should catch a string thrown by a test and record it as an error.
* Should catch something else thrown by a test and record it as an error.
For all tests
* Should call before_all once before the first before_each.
* Should call before_each once per test.
* Should call after_each once per test.
* Should call after_all once after the last after_each.
* Should print output. Test with one of each kind of test above to make sure all
cout statements happen correctly. Hijack cout before calling ExecuteSuite and
restore it after. Split the recorded cout output into lines for easier order
checking while allowing for parallelism.
*/
TEST(MakeTestSuite, ShouldDeduceTypesFromABracedListWithDefaultOptions) {
  auto results = ExecuteSuite(MakeTestSuite(
      "add", [](int a, int b) { return a + b; },
      {MakeTest("adds", 5, make_tuple(2, 3)),
       MakeTest("adds wrongly", 6, make_tuple(2, 3))}));
  EXPECT_THAT(results.Total(), Eq(2));
  EXPECT_THAT(results.Passed(), Eq(1));
  EXPECT_THAT(results.Failed(), Eq(1));
}

TEST(MakeTestSuite, ShouldOwnItsTestsWhenStoredInAVariable) {
  auto suite = MakeTestSuite(
      "echo", [](string text) { return text; },
      {MakeTest("a string too long for the small string optimization",
                string("the quick brown fox jumps over the lazy dog"),
                make_tuple(
                    string("the quick brown fox jumps over the lazy dog")))});
  auto results = ExecuteSuite(suite);
  EXPECT_THAT(results.Passed(), Eq(1));
}

TEST(ExecuteSuite, ShouldSupportResultsWithoutAStreamOperator) {
  auto results = ExecuteSuite(MakeTestSuite(
      "one", []() { return std::vector<int>{1}; },
      {MakeTest("wrong", std::vector<int>{2}, make_tuple())}));
  EXPECT_THAT(results.Failed(), Eq(1));
}

// TODO: Test InterceptCout.
// TODO: Test container printer prints initializer_lists and other non-vector
// containers.
// TODO: Test SkipTest
} // End namespace
