# force all graph-related options to default value
reset

# alias for the name of the file
#fname = "plotFUNC1.dat"
fname = "plotDERIV1.dat"

# title
set title "discontinuous and smoothed function"
# grid
set grid
# x and y axis label
set xlabel "x"
# plot command funtions
#plot fname using 1:2 title "f(x)" with lines, \
#     fname using 1:3 title "f_(smooth)(x)" with lines

# plot command derivatives
plot fname using 1:2 title "df/dx (x)" with lines, \
     fname using 1:3 title "dfsmooth/dx (x)" with lines
