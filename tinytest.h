#ifndef TinyTest__tinytest_h__
#define TinyTest__tinytest_h__
/***************************************************************************************
 * @file tinytest.h        *
 *                                                                                     *
 * @brief Defines structs and functions for implementing TinyTest.        *
 * @copyright Copyright 2023 Tom Hicks <headhunter3@gmail.com>        * Licensed
 * under the MIT license see the LICENSE file for details.                    *
 ***************************************************************************************/

#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <regex>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include <cpputils/pretty_print.h>

namespace TinyTest {

/// @defgroup tests Tests
/// @defgroup test_suites Test Suites
/// @defgroup test_results Test Results
/// @defgroup test_execution Test Execution
/// @defgroup configure_functions Configure Functions
/// @defgroup compare_functions Compare Functions
/// @defgroup helpers Helpers

/// @addtogroup configure_functions
/// @{

/// @brief This is a type that represents a setup or teardown function for
/// tests.
using TestConfigureFunction = std::function<void()>;

/// @brief This is a type that represents an optional setup or teardown function
/// for tests.
using MaybeTestConfigureFunction = std::optional<TestConfigureFunction>;

/// @brief This is the default configure function.
/// @return The default configure function. This is currently std::nullopt.
MaybeTestConfigureFunction DefaultTestConfigureFunction();

/// @brief Combines multiple test configure functions into a single one.
/// @param first The first setup function if this is nullopt it is ignored.
/// @param second The second setup function if this is nullopt it is ignored.
/// @return The resulting setup function or nullopt if both first and second are
/// nullopt.
MaybeTestConfigureFunction Coalesce(MaybeTestConfigureFunction first,
                                    MaybeTestConfigureFunction second);
/// @}

/// @addtogroup compare_functions
/// @{

/// @brief This is a type that represents a compare function for types of
/// TResult.
///
/// It should return true if the parameters are equal and false otherwise.
/// @tparam TResult The type of the parameters. This is the return type of the
/// function being tested.
template <typename TResult>
using TestCompareFunction =
    std::function<bool(const TResult &expected, const TResult &actual)>;

/// @brief This is a type that represents an optional compare function for types
/// of TResult.
/// @tparam TResult The type of the parameters. This is the return type of the
/// function being tested.
template <typename TResult>
using MaybeTestCompareFunction = std::optional<TestCompareFunction<TResult>>;

/// @brief This is the default compare function.
/// @tparam TResult The return type of the test function.
/// @return The default compare function. Currently this is std::nullopt.
template <typename TResult>
MaybeTestCompareFunction<TResult> DefaultTestCompareFunction();
/// @}

/// @addtogroup tests
/// @{

/// @brief One test: the inputs for the function under test, and the output to
/// expect. MakeTest creates one.
/// @tparam TResult The type of the expected output. The result is stored, so
/// this is a value type, also when the function returns a reference: use
/// std::string for a function that returns const std::string&.
/// @tparam ...TInputParams The types of the input parameters.
template <typename TResult, typename... TInputParams> struct TestCase {
  static_assert(!std::is_reference_v<TResult>,
                "TestCase stores the expected output, so TResult cannot be a "
                "reference. Use std::string instead of const std::string&.");

  /// The label of the test.
  std::string name;

  /// The output to expect from the function under test.
  TResult expected;

  /// The parameters to call the function under test with.
  std::tuple<TInputParams...> inputs;

  /// Decides if the test passes, instead of the compare function of the suite.
  /// Use this to check for side effects of the test. Returns true if the test
  /// passes.
  MaybeTestCompareFunction<TResult> compare = std::nullopt;

  /// Called before the test, to set up the environment.
  MaybeTestConfigureFunction before_each = std::nullopt;

  /// Called after the test, to clean up.
  MaybeTestConfigureFunction after_each = std::nullopt;

  /// If false, the test counts as skipped and none of its functions are called.
  bool is_enabled = true;
};

/// @brief Makes a TestCase from the given parameters.
/// @tparam TResult The result type of the test.
/// @tparam ...TInputParams The types of parameters sent to the test function.
/// @param test_name The label for this test. For example "should calculate the
/// interest".
/// @param expected The expected output of calling the test function with these
/// input parameters.
/// @param input_params The input parameters to use when calling the test
/// function.
/// @param test_compare_function An optional function that can be used to
/// Compare the expected and actual return values. This is good for when you
/// only care about certain fields being equal.
/// @param before_each This is called to setup the environment before running
/// the test. This is where you should build mocks, setup spies, and set any
/// other values you need before calling the test function.
/// @param after_each This is called after each test run to cleanup anything
/// allocated in before_each.
/// @param is_enabled If false this test run is not executed and considered
/// skipped for reporting purposes.
/// @return A TestCase to put in a test suite.
template <typename TResult, typename... TInputParams>
TestCase<TResult, TInputParams...>
MakeTest(const std::string &test_name, const TResult &expected,
         std::tuple<TInputParams...> input_params,
         MaybeTestCompareFunction<TResult> test_compare_function = std::nullopt,
         MaybeTestConfigureFunction before_each = std::nullopt,
         MaybeTestConfigureFunction after_each = std::nullopt,
         bool is_enabled = true) {
  return {test_name,   expected,   std::move(input_params), test_compare_function,
          before_each, after_each, is_enabled};
}
/// @brief Create a test for a function without input parameters.
template <typename TResult>
TestCase<TResult> MakeTest(const std::string &test_name,
                            const TResult &expected) {
  return MakeTest(test_name, expected, std::tuple<>{});
}
/// @}

/// @addtogroup test_suites
/// @{

/// @brief A function to test, and the tests to run it with. It owns its tests.
/// MakeTestSuite creates one.
/// @tparam TResult The type of the expected outputs. See TestCase.
/// @tparam ...TInputParams The types of the input parameters of the function.
template <typename TResult, typename... TInputParams> struct TestSuite {
  /// The label of the suite.
  std::string name;

  /// The function to test. It is called once for each test.
  std::function<TResult(TInputParams...)> function_to_test;

  /// The tests to run.
  std::vector<TestCase<TResult, TInputParams...>> tests;

  /// Decides if a test passes. Without one, the outputs are compared with ==.
  MaybeTestCompareFunction<TResult> compare = std::nullopt;

  /// Called once, before the first test.
  MaybeTestConfigureFunction before_all = std::nullopt;

  /// Called once, after the last test.
  MaybeTestConfigureFunction after_all = std::nullopt;

  /// If false, all tests count as skipped.
  bool is_enabled = true;
};

/// @brief The former name of the vector-backed suite type.
template <typename TResult, typename... TInputParams>
using VectorTestSuite = TestSuite<TResult, TInputParams...>;

/// @brief Makes a TestSuite from the given parameters.
/// @tparam TResult The return type of function_to_test.
/// @tparam TFunctionToTest The type of function_to_test.
/// @tparam ...TInputParams The parameter types of function_to_test.
/// @param suite_name The label for this test suite.
/// @param function_to_test The function to test.
/// @param test_data The configuration for the test runs as a vector.
/// @param compare An optional compare function to use when evaluating test
/// results.
/// @param before_all An optional function to run before the first test.
/// @param after_all An optional function to run after the last test.
/// @param is_enabled If false the test suite is skipped. All tests in the suite
/// will be reported as skipped.
/// @return The test suite, for ExecuteSuite.
template <typename TResult, typename TFunctionToTest, typename... TInputParams>
TestSuite<TResult, TInputParams...>
MakeTestSuite(const std::string &suite_name, TFunctionToTest function_to_test,
              const std::vector<TestCase<TResult, TInputParams...>> &test_data,
              MaybeTestCompareFunction<TResult> compare = std::nullopt,
              MaybeTestConfigureFunction before_all = std::nullopt,
              MaybeTestConfigureFunction after_all = std::nullopt,
              bool is_enabled = true) {
  return {suite_name, function_to_test, test_data, compare,
          before_all, after_all,        is_enabled};
}

/// @brief Makes a test suite from a braced list of tests, so the types can be
/// deduced in MakeTestSuite("name", fn, {MakeTest(...), ...}).
///
/// The tests are copied into a vector: a std::initializer_list does not own its
/// items, so a suite holding one would dangle once stored in a variable.
template <typename TResult, typename TFunctionToTest, typename... TInputParams>
TestSuite<TResult, TInputParams...> MakeTestSuite(
    const std::string &suite_name, TFunctionToTest function_to_test,
    std::initializer_list<TestCase<TResult, TInputParams...>> test_data,
    MaybeTestCompareFunction<TResult> compare = std::nullopt,
    MaybeTestConfigureFunction before_all = std::nullopt,
    MaybeTestConfigureFunction after_all = std::nullopt,
    bool is_enabled = true) {
  return MakeTestSuite(
      suite_name, function_to_test,
      std::vector<TestCase<TResult, TInputParams...>>(test_data), compare,
      before_all, after_all, is_enabled);
}
/// @}

/// @addtogroup helpers
/// @{

/// @brief Intercepts cout, executes the function and returns a string with all
/// text sent to cout while running the function.
///
/// cout is restored even if the function throws. The exception is passed on.
/// @tparam TFunction The type of function_to_execute.
/// @tparam ...TParameters The types of the arguments.
/// @param function_to_execute The function to execute. This can be anything
/// callable, and its result is ignored.
/// @param args The arguments to call function_to_execute with. Leave it out if
/// the function takes none.
/// @return A string containing all text written to cout by function_to_execute.
template <typename TFunction, typename... TParameters>
std::string InterceptCout(TFunction &&function_to_execute,
                          std::tuple<TParameters...> args = {}) {
  std::ostringstream os;
  struct CoutRestorer {
    std::streambuf *saved_buffer;
    ~CoutRestorer() { std::cout.rdbuf(saved_buffer); }
  } restorer{std::cout.rdbuf(os.rdbuf())};

  static_cast<void>(std::apply(
      std::forward<TFunction>(function_to_execute), std::move(args)));
  return os.str();
}

/// @brief This function compares two vectors.
/// @tparam TChar The character type of the stream to write to.
/// @tparam TTraits The character_traits type of the stream to write to.
/// @tparam TItem The type of item in the vectors.
/// @param error_message The stream to write error messages to.
/// @param expected The expected vector.
/// @param actual The actual vector.
/// @return The error_message stream.
template <typename TChar, typename TTraits, typename TItem>
auto &Compare(std::basic_ostream<TChar, TTraits> &error_message,
              std::vector<TItem> expected, std::vector<TItem> actual);

/// @}

/// @addtogroup test_results

/// @brief Represents the results of running some number of tests.
///
/// This type may evolve over time, but currently it tracks:
/// * The total number of tests run.
/// * The number of failures and any messages sent with the failures.
/// * The number of tests skipped and any messages sent with the skips.
/// * The number of tests with errors and any error messages sent with the
/// errors.
///    * __Note:__ Errors do not count as test runs. Errored tests will be
///    recorded as a passed/failed/skipped test separately.
/// * The number of passed tests.
class TestResults {
public:
  /// @brief Creates an empty TestResults instance representing no tests run.
  TestResults();

  /// @brief Creates a new TestResults instance that is a copy of other.
  /// @param other
  TestResults(const TestResults &other);

  /// @brief Creates a new TestResults instance with specific counts.
  /// @param errors The number of errors while running the tests.
  /// @param failed The number of failed tests.
  /// @param passed The number of passed tests.
  /// @param skipped The number of skipped tests.
  /// @param total The total number of tests run. This should equal the sum of
  /// failed, passed, and skipped tests.
  /// @param error_messages The list of error messages.
  /// @param failure_messages The list of failure messages.
  /// @param skip_messages The list of skip messages.
  TestResults(uint32_t errors, uint32_t failed, uint32_t passed,
              uint32_t skipped, uint32_t total,
              std::vector<std::string> error_messages,
              std::vector<std::string> failure_messages,
              std::vector<std::string> skip_messages);

  /// @brief Adds an error. This increments errors.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Error();

  /// @brief Adds an error with a message. This increments errors as well as
  /// saving the error message.
  /// @param message The error message.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Error(std::string message);

  /// @brief Adds a failed test. This increments total and failed.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Fail();

  /// @brief Adds a failed test with a message. This increments total and failed
  /// as well as saving the failure message.
  /// @param message The reason the test failed.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Fail(const std::string &message);

  /// @brief Adds a passed test. This increments total and passed.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Pass();

  /// @brief Adds a skipped test. This increments total and skipped.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Skip();

  /// @brief Adds a skipped test with a message. This increments total and
  /// skipped as well as saving the skip message.
  /// @param message The reason the test was skipped.
  /// @return A reference to this instance. Used for chaining.
  TestResults &Skip(const std::string &message);

  /// @brief Getter for the list of error messages.
  /// @return
  std::vector<std::string> ErrorMessages() const;

  /// @brief Getter for the count of errors.
  /// @return
  uint32_t Errors() const;

  /// @brief Getter for the count of failed tests.
  /// @return The count of failed tests.
  uint32_t Failed() const;

  /// @brief Getter for the list of failure messages.
  /// @return The list of failure messages.
  std::vector<std::string> FailureMessages() const;

  /// @brief Getter for the count of passed tests.
  /// @return The count of passed tests.
  uint32_t Passed() const;

  /// @brief Getter for the count of skipped tests.
  /// @return The count of skipped tests.
  uint32_t Skipped() const;

  /// @brief Getter for the list of skip messages.
  /// @return The list of skip messages.
  std::vector<std::string> SkipMessages() const;

  /// @brief Getter for the count of total tests.
  /// @return The count of total tests run.
  uint32_t Total() const;

  /// @brief Returns the combination of this and another TestResults instance.
  /// @param other The other TestResults instance to add to this one.
  /// @return The combination of the two TestResults instances.
  TestResults operator+(const TestResults &other) const;

  /// @brief Adds another TestResults to this one and returns a reference to
  /// this instance.
  /// @param other The other TestResults instance to add to this one.
  /// @return A reference to this instance.
  TestResults &operator+=(const TestResults &other);

private:
  std::vector<std::string> error_messages_;
  uint32_t errors_;
  uint32_t failed_;
  std::vector<std::string> failure_messages_;
  uint32_t passed_;
  std::vector<std::string> skip_messages_;
  uint32_t skipped_;
  uint32_t total_;
};

/// @brief Writes a friendly version of results to the provided stream.
/// @param os The stream to write to.
/// @param results The TestResults to write.
void PrintResults(std::ostream &os, TestResults results);

/// @addtogroup test_execution
/// @{

/// @brief This function marks a test as skipped with an optional reason.
/// @param results The TestResults to update.
/// @param suite_label The label for the test suite.
/// @param test_label The label for the test.
/// @param reason The optional reason the test is being skipped.
/// @return The TestResults for chaining.
TestResults &SkipTest(TestResults &results, const std::string &suite_label,
                      const std::string &test_label,
                      std::optional<const std::string> reason = std::nullopt);

/// @brief Executes a TestSuite.
/// @tparam TResult The result type of the test.
/// @tparam TInputParams... The types of parameters sent to the test function.
/// @param suite_label The label for this test suite. For example a class name
/// such as "MortgageCalculator".
/// @param function_to_test The function to be tested. It will be called with
/// std::apply and a std::tuple<TInputParams...> made from each item in tests.
/// @param tests A vector of test runs. A braced list works too.
/// @param suite_Compare A function used to Compare the expected and actual test
/// results. This can be overridden per test by setting test_Compare.
/// @param before_all This is called once before the first test. This is where
/// you should build mocks, setup spies, and test fixtures.
/// @param after_all This is called once after the last test, to clean up
/// anything allocated in before_all.
/// @param is_enabled If false the test is reported as skipped. If true the test
/// is run as normal.
template <typename TResult, typename... TInputParams>
TestResults
ExecuteSuite(std::string suite_label,
             std::function<TResult(TInputParams...)> function_to_test,
             const std::vector<TestCase<TResult, TInputParams...>> &tests,
             MaybeTestCompareFunction<TResult> suite_Compare = std::nullopt,
             MaybeTestConfigureFunction before_all = std::nullopt,
             MaybeTestConfigureFunction after_all = std::nullopt,
             bool is_enabled = true);

/// @brief Overload that lets a braced list of tests deduce its types.
template <typename TResult, typename... TInputParams>
TestResults
ExecuteSuite(std::string suite_label,
             std::function<TResult(TInputParams...)> function_to_test,
             std::initializer_list<TestCase<TResult, TInputParams...>> tests,
             MaybeTestCompareFunction<TResult> suite_Compare = std::nullopt,
             MaybeTestConfigureFunction before_all = std::nullopt,
             MaybeTestConfigureFunction after_all = std::nullopt,
             bool is_enabled = true) {
  return ExecuteSuite(
      suite_label, function_to_test,
      std::vector<TestCase<TResult, TInputParams...>>(tests), suite_Compare,
      before_all, after_all, is_enabled);
}

/// @brief Executes a TestSuite.
/// @tparam TResult The result type of the test.
/// @tparam TInputParams... The types of parameters sent to the test function.
/// @param test_suite The test suite to run.
template <typename TResult, typename... TInputParams>
TestResults ExecuteSuite(const TestSuite<TResult, TInputParams...> &test_suite);
/// @}

template <typename TResult>
MaybeTestCompareFunction<TResult> DefaultTestCompareFunction() {
  return std::nullopt;
}

template <typename TChar, typename TTraits, typename TItem>
auto &Compare(std::basic_ostream<TChar, TTraits> &error_message,
              std::vector<TItem> expected, std::vector<TItem> actual) {
  if (expected.size() != actual.size()) {
    error_message << "size mismatch expected: " << expected.size()
                  << ", actual: " << actual.size();
    return error_message;
  }

  for (size_t index = 0; index < expected.size(); index++) {
    if (expected[index] != actual[index]) {
      error_message << "vectors differ at index " << index << ", ";
      CPPUtils::PrettyPrint(error_message, expected[index]) << " != ";
      CPPUtils::PrettyPrint(error_message, actual[index]) << ", expected: ";
      CPPUtils::PrettyPrint(error_message, expected) << ", actual: ";
      CPPUtils::PrettyPrint(error_message, actual);
      return error_message;
    }
  }
  return error_message;
}

template <typename TResult, typename... TInputParams>
TestResults
ExecuteSuite(std::string suite_label,
             std::function<TResult(TInputParams...)> function_to_test,
             const std::vector<TestCase<TResult, TInputParams...>> &tests,
             MaybeTestCompareFunction<TResult> suite_Compare,
             MaybeTestConfigureFunction before_all,
             MaybeTestConfigureFunction after_all, bool is_enabled) {
  TestResults results;
  if (!is_enabled) {
    std::cout << "🚧Skipping suite: " << suite_label
              << " because it is disabled." << std::endl;
    for (const auto &test : tests) {
      SkipTest(results, suite_label, test.name, "the suite is disabled.");
    }
    return results;
  }
  if (tests.size() == 0) {
    std::cout << "🚧Skipping suite: " << suite_label << " because it is empty."
              << std::endl;
    return results;
  }
  std::cout << "🚀Beginning Suite: " << suite_label << std::endl;

  // Step 1: Suite Setup

  if (before_all.has_value()) {
    (*before_all)();
  }

  // Step 2: Execute Tests
  for_each(tests.begin(), tests.end(),
           [&suite_label, &function_to_test, &results,
            &suite_Compare](TestCase<TResult, TInputParams...> test_data) {
             // Step 2a: Name what we need from the test.
             const std::string &test_label = test_data.name;
             const std::string qualified_test_label =
                 suite_label + "::" + test_label;
             const TResult &expected_output = test_data.expected;
             TestCompareFunction<TResult> Compare_function =
                 test_data.compare.has_value() ? *test_data.compare
                 : suite_Compare.has_value()
                     ? *suite_Compare
                     : [](const TResult &l, const TResult &r) {
                         return l == r;
                       };

             if (!test_data.is_enabled) {
               SkipTest(results, suite_label, test_label);
               return;
             }

             // Step 2b: Test Setup
             std::cout << "  Beginning Test: " << test_label << std::endl;
             if (test_data.before_each.has_value()) {
               (*test_data.before_each)();
             }

             bool did_throw = false;
             TResult actual;
             try {
               // Step 2c: Execute the test method in a nested try block so we
               // can log that it threw.
               try {
                 actual = std::apply(function_to_test, test_data.inputs);
               } catch (...) {
                 did_throw = true;
                 actual = TResult{};
                 std::rethrow_exception(std::current_exception());
               }
             } catch (const std::exception &ex) {
               std::ostringstream os;
               os << "Caught exception \"" << ex.what() << "\".";
               results.Error(qualified_test_label + " " + os.str());
               std::cout << "    🔥ERROR: " << os.str() << std::endl;
             } catch (const std::string &message) {
               std::ostringstream os;
               os << "Caught string \"" << message << "\".";
               results.Error(qualified_test_label + " " + os.str());
               std::cout << "    🔥ERROR: " << os.str() << std::endl;
             } catch (const char *message) {
               std::ostringstream os;
               os << "Caught c-string \"" << message << "\".";
               results.Error(qualified_test_label + " " + os.str());
               std::cout << "    🔥ERROR: " << os.str() << std::endl;
             } catch (...) {
               std::string message =
                   "Caught something that is neither an std::exception "
                   "nor an std::string.";
               results.Error(qualified_test_label + " " + message);
               std::cout << "    🔥ERROR: " << message << std::endl;
             }

             // Step 2d: Pass or fail.
             if (Compare_function(expected_output, actual) && !did_throw) {
               results.Pass();
               std::cout << "    ✅PASSED" << std::endl;
             } else {
               std::ostringstream os;
               os << "expected: ";
               CPPUtils::PrettyPrint(os, expected_output) << ", actual: ";
               CPPUtils::PrettyPrint(os, actual);
               results.Fail(qualified_test_label + " " + os.str());
               std::cout << "    ❌FAILED: " << os.str() << std::endl;
             }

             // Step 2e: Test Teardown
             if (test_data.after_each.has_value()) {
               (*test_data.after_each)();
             }
             std::cout << "  Ending Test: " << test_label << std::endl;
           });

  // Step 3: Suite Teardown
  if (after_all.has_value()) {
    (*after_all)();
  }
  std::cout << "Ending Suite: " << suite_label << std::endl;
  return results;
}

template <typename TResult, typename... TInputParams>
TestResults
ExecuteSuite(const TestSuite<TResult, TInputParams...> &test_suite) {
  return ExecuteSuite<TResult, TInputParams...>(
      test_suite.name, test_suite.function_to_test, test_suite.tests,
      test_suite.compare, test_suite.before_all, test_suite.after_all,
      test_suite.is_enabled);
}

} // End namespace TinyTest

#endif // End !defined(TinyTest__tinytest_h__)
