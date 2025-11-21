Desciption:
    A discontinuous function f was given in the tutorial sheet
    and a desired smooth continuous function approximation of f
    is obtained using sigmoidal smoothing. The implementation of
    the functions is contained in header file funcs.h.

    The implementation of backward, central and forward finite 
    difference is given in finite_diff for the discontinuous and
    smoothed function.

    Finite difference implementation was tested using test_finite_diff
    file.

    My solution implementation is contained in main_v2.cpp.

    Lastly plot_data folder contains data for different sigma values and 
    a gnuplot script to facilitate the plotting procedure.

Additional information:
    File main.cpp, plot_cfd_f, plot_derivatives, plot_values and CMakeLists were
    given by the introduction to ad team.

    Modification of CMakeLists was not done. My solution implementation is not designed
    to be compiled using CMake. Since all the header files are contained in the same directory.

    The code was compiled using g++ compiler in a machine running Windows 11 using WSL.

