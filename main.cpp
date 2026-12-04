#include <algorithm>
#include <cerrno>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <string>
#include <system_error>

using namespace std;

double calculateY(double x, int n) {
  double y;

  if (x <= 0) {
    y = 0;

    for (int i = 0; i <= n; i++) {
      y += (x - i) * (x - i);
      if (i == n) {
        break;
      }
    }
  } else {
    y = 1;

    for (int i = 1; i < n; i++) {
      for (int j = 0; j < n; j++) {
        y *= (x - i - j);
      }
    }
  }

  return y;
}

bool CheckValidParams(int n) { return n >= 0; }

bool CheckValidInput(double a, double b, double h) {
  return isfinite(a) && isfinite(b) && isfinite(h) && a <= b && h > 0;
}

#ifndef UNIT_TEST

int main(int argc, char *argv[]) {
  int n;
  double a, b, h;

  cout << "Enter n: ";

  if (!(cin >> n) || !CheckValidParams(n)) {
    cout << "Error: n must be non-negative.\n";
    return 1;
  }

  cout << "Enter a and b: ";

  if (!(cin >> a >> b) || a > b) {
    cout << "Error: incorrect interval.\n";
    return 1;
  }

  cout << "Enter step h: ";

  if (!(cin >> h) || !CheckValidInput(a, b, h)) {
    cout << "Error: require finite numbers and h > 0.\n";
    return 1;
  }

  if (a < b && h <= b - a && a + h == a) {
    cout << "Error: step is too small to advance x.\n";
    return 1;
  }

  // до режимів y (TXT) і n (консоль) додано c (CSV).
  string choice;
  cout << "Save results to file? (y = TXT, n = no file, c = CSV): ";
  if (!(cin >> choice) || (choice != "y" && choice != "Y" && choice != "n" &&
                           choice != "N" && choice != "c" && choice != "C")) {
    cout << "Error: choose y, n or c.\n";
    return 1;
  }

  bool saveCsv = choice == "c" || choice == "C";
  ofstream outFile;
  filesystem::path outputPath;

  if (choice == "y" || choice == "Y" || saveCsv) {
    string fileName;

    // зчитуємо весь шлях до файлу, включно з пробілами.
    cout << "Enter file name (existing file will be overwritten): ";
    if (!getline(cin >> ws, fileName) ||
        !filesystem::path(fileName).has_filename()) {
      cout << "Error: enter a file path.\n";
      return 1;
    }

    outputPath = fileName;
    if (!outputPath.has_extension()) {
      outputPath += saveCsv ? ".csv" : ".txt";
    }
    // Просте ім'я зберігаємо в папці програми незалежно від папки запуску.
    if (!outputPath.has_parent_path() && argc > 0) {
      outputPath = filesystem::path(argv[0]).parent_path() / outputPath;
    }

    error_code fileError;
    const auto absolutePath = filesystem::absolute(outputPath, fileError);
    if (!fileError) {
      outputPath = absolutePath;
      errno = 0;
      outFile.open(outputPath);
      if (!outFile) {
        fileError = errno ? error_code(errno, generic_category())
                          : make_error_code(errc::io_error);
      }
    }
    if (fileError) {
      cout << "Could not open " << outputPath << " (" << fileError.message()
           << "). Console output only.\n";
    } else if (saveCsv) {
      // CSV містить заголовок і числа з десятковою крапкою.
      outFile.imbue(locale::classic());
      outFile << setprecision(numeric_limits<double>::max_digits10) << "x,y\n";
    }
  }

  // рахуємо x за індексом, щоб не накопичувати похибку кроку.
  const long double step = h;
  const long double end = b;
  const long double tolerance = 16 * numeric_limits<double>::epsilon();
  double previous = a;

  for (unsigned long long k = 0;; k++) {
    const long double candidate =
        fma(static_cast<long double>(k), step, static_cast<long double>(a));
    double x = static_cast<double>(candidate);

    if (k > 0 && candidate > end) {
      const long double excess = (candidate - end) / step;
      if (x != b && excess > min(1e-6L, tolerance * k)) {
        break;
      }
      x = b;
    }

    if (k > 0 && x <= previous) {
      cout << "Error: step is too small to advance x.\n";
      return 1;
    }

    double y = calculateY(x, n);
    if (!isfinite(y)) {
      cout << "Error: result is outside the range of double.\n";
      return 1;
    }

    cout << "x = " << x << ", y = " << y << '\n';

    if (outFile.is_open()) {
      if (saveCsv) {
        outFile << x << ',' << y << '\n';
      } else {
        outFile << "x = " << x << ", y = " << y << '\n';
      }
    }

    if (x == b) {
      break;
    }
    if (k == numeric_limits<unsigned long long>::max()) {
      cout << "Error: too many points in the interval.\n";
      return 1;
    }
    previous = x;
  }

  // підтверджуємо збереження після завершення запису.
  if (outFile.is_open()) {
    outFile.close();
    if (!outFile) {
      cout << "Error: could not write all results to " << outputPath << ".\n";
      return 1;
    }
    cout << "Results saved to " << outputPath << ".\n";
  }

  return 0;
}

#endif
