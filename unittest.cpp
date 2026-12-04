#if defined(_MSC_VER)

#include "CppUnitTest.h"
#include "pch.h"

#define UNIT_TEST
#include "main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1 {
TEST_CLASS(UnitTest1){public :

                          TEST_METHOD(TestNegativeX){
                              Assert::AreEqual(14.0, calculateY(-1, 2), 0.001);
}

TEST_METHOD(TestZeroX) { Assert::AreEqual(5.0, calculateY(0, 2), 0.001); }

TEST_METHOD(TestPositiveX) { Assert::AreEqual(0.0, calculateY(1, 2), 0.001); }

TEST_METHOD(TestNZero) { Assert::AreEqual(4.0, calculateY(-2, 0), 0.001); }

TEST_METHOD(TestValidN) { Assert::IsTrue(CheckValidParams(2)); }

TEST_METHOD(TestInvalidN) { Assert::IsFalse(CheckValidParams(-1)); }

TEST_METHOD(TestValidInput) { Assert::IsTrue(CheckValidInput(-2, 2, 1)); }

TEST_METHOD(TestInvalidInterval) { Assert::IsFalse(CheckValidInput(5, 2, 1)); }

TEST_METHOD(TestZeroStep) { Assert::IsFalse(CheckValidInput(-2, 2, 0)); }

TEST_METHOD(TestNegativeStep) { Assert::IsFalse(CheckValidInput(-2, 2, -1)); }
}
;
}
//
#else

#include <cmath>
#include <iostream>
#include <string>

#define UNIT_TEST
#include "main.cpp"

using namespace std;

int passed = 0;
int failed = 0;

void checkEqual(double expected, double actual, const string &name) {
  if (fabs(expected - actual) < 0.001) {
    cout << "[PASSED] " << name << '\n';
    passed++;
  } else {
    cout << "[FAILED] " << name << " Expected: " << expected
         << ", Actual: " << actual << '\n';
    failed++;
  }
}

void checkTrue(bool condition, const string &name) {
  if (condition) {
    cout << "[PASSED] " << name << '\n';
    passed++;
  } else {
    cout << "[FAILED] " << name << '\n';
    failed++;
  }
}

void checkFalse(bool condition, const string &name) {
  checkTrue(!condition, name);
}

int main() {
  checkEqual(14.0, calculateY(-1, 2), "Negative X");
  checkEqual(5.0, calculateY(0, 2), "Zero X");
  checkEqual(0.0, calculateY(1, 2), "Positive X");
  checkEqual(4.0, calculateY(-2, 0), "N equals zero");

  checkTrue(CheckValidParams(2), "Valid N");
  checkFalse(CheckValidParams(-1), "Invalid N");

  checkTrue(CheckValidInput(-2, 2, 1), "Valid input");
  checkFalse(CheckValidInput(5, 2, 1), "Invalid interval");
  checkFalse(CheckValidInput(-2, 2, 0), "Zero step");
  checkFalse(CheckValidInput(-2, 2, -1), "Negative step");

  cout << "\nPassed: " << passed << '\n';
  cout << "Failed: " << failed << '\n';

  return failed == 0 ? 0 : 1;
}

#endif
