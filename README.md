# Webcam-Filters
Simple OpenCV App for different webcam filters.

GUI works by pressing escape to exit.

Following Filters Supported:

- Sobel

- Cartoon

- Pencil

- HSV

- Red

- Blue

- Green

- Negative

## Tests

Needs OpenCV installed.

```sh
cmake -S tests -B build-tests
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```
