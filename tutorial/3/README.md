Description:
    Starting with a simplified implementation of an MLP the main goal 
    of the tutorial is to get familiar with AD header file, which was
    also provided along with the problem sheet. 

    mlp_v2.cpp contains my solution to the 3rd problem sheet.

To have in mind:
    tape is a global static structure, therefore calling ad::adjoint_t::tape::reset()
    is required at the end of the function call mlp_a_x.

Additional information:
    The code solves until task 3 of the problem sheet. To solve task 
    4 one only needs to change the role of x with p.

    The code was executed in my personal machine using WSL with 
    windows 11. Eigen and ad directories are located in src/include
    directory, eigen3 is the name of the outer most directory containing
    Eigen header files, similarly ad is the name of the outer most directory
    containing ad header file.

    ad header file requires c++ 20 standard.

    The code was compiled using the following command
        g++ -Wall -Wextra -std=c++20 name_file.cpp -o output_file.exe
