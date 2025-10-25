set terminal pdf
set output "value_plot.pdf"
plot "value_data.txt" using 1:2 title "f(x)",\
     "value_data.txt" using 1:3 w l title "f_{smoothed}(x)"
