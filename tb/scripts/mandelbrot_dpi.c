#include <Python.h>
#include <stdio.h>
#include "svdpi.h"

DPI_DLLESPEC
int python_pixel(
    int px,
    int py,
    const svOpenArrayHandle x,
    const svOpenArrayHandle y
) {
    Py_Initialize();
    return PyRun_SimpleString("print('Hello from Python', flush=True)");
}