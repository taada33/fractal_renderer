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
    static int python_ready = 0;

    if(python_ready == 0){
        int py_test;
        Py_Initialize();
        
        py_test = PyRun_SimpleString(
            "import sys\n"
            "sys.path.insert(0, 'tb/scripts')\n"    
        );
        
        if(py_test == -1){
            return -1;
        }
        
        python_ready = 1;
    }

    PyObject *module = NULL, *func = NULL, *args = NULL, *pixelTrace = NULL, *xtrace = NULL, *ytrace = NULL;
    Py_ssize_t xSize = 0, ySize = 0;

    module = PyImport_ImportModule("mandelbrot_fixed");
    
    if(module == NULL) {
        goto cleanup;
    }   

    func = PyObject_GetAttrString(module, "pixel_trace_function");
    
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
    
    // pass pixelTrace results to x and y handles.
    
    xtrace = PyList_GetItem(pixelTrace, 0);
    ytrace = PyList_GetItem(pixelTrace, 1);
    
    if(xtrace == NULL || ytrace == NULL) {
        goto cleanup;
    }

    xSize = PyList_Size(xtrace);
    ySize = PyList_Size(ytrace);

    if(xSize == -1 || ySize != xSize || xSize > svSize(x,1)){
        goto cleanup;
    }


    for(int i = 0; i < xSize; i++) {
        PyObject *xitem = PyList_GetItem(xtrace,i);
        if(xitem == NULL){
            goto cleanup;
        }
        long long value = PyLong_AsLongLong(xitem);
        if(value == -1 && PyErr_Occurred()){
            goto cleanup;
        }
        long long *xpointer = (long long *)svGetArrElemPtr1(x, i);
        if(xpointer == NULL){
            goto cleanup;
        }
        *xpointer = value;
    }
    

    for(int i = 0; i < ySize; i++) {
        PyObject *yitem = PyList_GetItem(ytrace,i);
        if(yitem == NULL){
            goto cleanup;
        }
        long long value = PyLong_AsLongLong(yitem);
        if(value == -1 && PyErr_Occurred()){
            goto cleanup;
        }
        long long *ypointer = (long long *)svGetArrElemPtr1(y, i);
        if(ypointer == NULL){
            goto cleanup;
        }
        *ypointer = value;
    }

    Py_DECREF(module);
    Py_DECREF(func);
    Py_DECREF(args);
    Py_DECREF(pixelTrace);
    return xSize-1;

    cleanup:
        PyErr_Print();
        Py_XDECREF(module);
        Py_XDECREF(func);
        Py_XDECREF(args);
        Py_XDECREF(pixelTrace);
        return -1;
}