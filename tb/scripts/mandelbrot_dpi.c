#include <Python.h>
#include <stdio.h>
#include "svdpi.h"

#ifdef __cplusplus
extern "C"
#endif

DPI_DLLESPEC
int python_pixel(
    int px,
    int py,
    int width,
    int height,
    int M,
    int N,
    int i_limit,
    const svOpenArrayHandle x,
    const svOpenArrayHandle y
) {
    Py_Initialize();
    PyRun_SimpleString(
        "import sys\n"
        "sys.path.insert(0, 'tb/scripts')\n"    
    );

    PyObject *module = NULL, *func = NULL, *args = NULL, *pixelTrace = NULL;
    
    module = PyImport_ImportModule("mandelbrot_fixed");
    
    if(module == NULL) {
        goto cleanup;
    }   

    func = PyObject_GetAttrString(module, "pixel_trace");
    
    if(func == NULL) {
        goto cleanup;
    }
    
    args = Py_BuildValue("(iiiiiii)", px, py, width, height, M, N, i_limit);

    if(args == NULL) {
        goto cleanup;
    }

    pixelTrace = PyObject_CallObject(func, args);
    
    if(pixelTrace == NULL) {
        goto cleanup;
    }

    Py_DECREF(module);
    Py_DECREF(func);
    Py_DECREF(args);

    // pass pixelTrace results to x and y handles.


    Py_DECREF(pixelTrace);
    return 0;

    cleanup:
        PyErr_Print();
        Py_XDECREF(module);
        Py_XDECREF(func);
        Py_XDECREF(args);
        Py_XDECREF(pixelTrace);
        return -1;

    
}