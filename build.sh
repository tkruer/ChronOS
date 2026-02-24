cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
./build/apps/demo/chronos_demo

ctest --test-dir build --output-on-failure
