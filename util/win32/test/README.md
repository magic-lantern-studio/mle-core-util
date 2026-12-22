# Windows 11 unit tests

Google Test unit tests for the static `mlutil` library on 64-bit Windows.
They need Visual Studio 2022 or later with C++, CMake 3.20 or later, Git and
an internet connection, because CMake downloads Google Test.

Build `util/win32/build/msvc17/mleutil.sln` first, which installs `mlutil` into
`MLE_ROOT`. Then, from the root of the repository:

```
cmake -S util/win32/test -B build/mlutil-test -A x64
cmake --build build/mlutil-test --config Debug
ctest --test-dir build/mlutil-test -C Debug --output-on-failure
```

Use `Release` in place of `Debug` to test the Release library.

* `mlutiltest` holds the tests written for Windows.
* The tests that hold for every platform are compiled from
  `util/linux/test/libmlutiltest`, so a change there affects both platforms.
  `compat/unistd.h` supplies the POSIX functions they use.

The GitHub Action *Unit Tests (Windows 11)* runs these tests after the Windows
build of `master` has completed.

Tests named `DISABLED_` show known defects of the library. Run them with
`mlutilTest.exe --gtest_also_run_disabled_tests`.
