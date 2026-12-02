C_Timer is a `Timer` library written in C and is meant to be an efficient and precise way of measuring elapsed time between two timestamps.
This can be used for benchmarking code by measuring execution time of algorithms or in realtime applications such as games (measuring FPS or adding DeltaTime).

The Library offers error-handling of functions and applies errno where applicable.

Follow these steps to setup the library and run the provided example:
Note: Make sure to have `CMake` and `Ninja` installed.

* Step 1: clone the repo into a local folder.

* Step 2: Create a `build` directory and navigate to it.

* Step 3: Run `cmake -DCMAKE_BUILD_TYPE=Release -G Ninja ..` then `ninja`

* Step 4: To execute the example run `./app/main.exe` Should take around 4-5 seconds and then the elapsed time will be printed.

Recommendation: Read the header file to see how the timer should be used.
