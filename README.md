# CMake Project Skeleton

A well-structured CMake project template with library, applications, and unit tests using CPM (CMake Package Manager) for dependency management.

## Project Structure

```
├── CMakeLists.txt              # Root CMake configuration
├── README.md                   # This file
├── LICENSE                     # License file
├── .gitignore                  # Git ignore rules
│
├── include/                    # Public header files
│
├── externals/                  # External dependencies via CPM
│
├── apps/                       # Applications
│   └── samples/

├── tests/                      # Test files
│   ├── CMakeLists.txt
│   └── example.cpp
│
└──  cmake/                      # CMake modules

```

## Dependencies

- CMake 3.20+
- C++20 compatible compiler
- **doctest** (v2.4.11) - Header-only testing framework
- **cxxopts** (v3.1.1) - Command line argument parser

All dependencies are automatically downloaded and configured via CPM.

## Building

### Quick Start
```bash
cmake -S . -B build  -DMYPROJECT_BUILD_SAMPLES=ON -DMYPROJECT_BUILD_TESTS=ON
cmake --build build -j$(nproc)
```

### Build Options
- `MYPROJECT_BUILD_SAMPLES=ON` - Build sample applications (default: ON for standalone)
- `MYPROJECT_BUILD_TESTS=ON` - Build test suite (default: ON for standalone)

## Running

### Sample Applications
```bash
# Hello World with cxxopts
./build/apps/samples/helloworld/myproject-helloworld --help
./build/apps/samples/helloworld/myproject-helloworld

# CPM Demo with cxxopts
./build/apps/samples/cpm_demo/cpm_demo --help
./build/apps/samples/cpm_demo/cpm_demo --first 10 --second 20 --operation multiply

# CPM Demo with doctest
./build/apps/samples/cpm_demo/cpm_demo_test
```

### Tests
```bash
# Run all tests
cd build
ctest

# Run specific test
./build/tests/myproject-test
```

## CPM Integration

This project uses CPM (CMake Package Manager) to manage external dependencies:

### doctest
- **Version**: 2.4.11
- **Usage**: Header-only testing framework
- **Targets**: `doctest::doctest`, `doctest::doctest_with_main`
- **Include**: `#include <doctest/doctest.h>`

### cxxopts
- **Version**: 3.1.1
- **Usage**: Command line argument parser
- **Targets**: `cxxopts::cxxopts`
- **Include**: `#include <cxxopts.hpp>`

### Adding New Dependencies
To add new dependencies via CPM, edit `externals/CMakeLists.txt`:

```cmake
CPMAddPackage(
  NAME package_name
  VERSION version_number
  GITHUB_REPOSITORY owner/repo
  GIT_TAG v1.0.0
  OPTIONS
    "OPTION_NAME value"
)
```

## Adding New Code

1. **New Library Module**: Add source files to `src/` and headers to `include/`
2. **New Application**: Add to `apps/samples/` directory and update `apps/samples/CMakeLists.txt`
3. **New Tests**: Add test files to `tests/` directory
4. **New Dependencies**: Add CPM configuration to `externals/CMakeLists.txt`

## Example Usage

### Using doctest
```cpp
#include <doctest/doctest.h>

TEST_CASE("Math operations") {
    SUBCASE("Addition") {
        CHECK(2 + 3 == 5);
    }
}
```

### Using cxxopts
```cpp
#include <cxxopts.hpp>

cxxopts::Options options("MyApp", "Description");
options.add_options()
    ("h,help", "Print help")
    ("v,value", "Value", cxxopts::value<int>()->default_value("42"));

auto result = options.parse(argc, argv);
```

## License

See LICENSE file for details.
