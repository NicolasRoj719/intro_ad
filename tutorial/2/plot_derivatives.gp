set terminal pdf
set output "derivative_plot.pdf"
plot "derivative_data.txt" using 1:2 title "df/dx(x)",\
     "derivative_data.txt" using 1:3 w l title "df_{smoothed}/dx(x)",\
     "derivative_data.txt" using 1:4 w l title "central finite diff f_{smoothed}(x)"
