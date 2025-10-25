set terminal pdf
set output "cfd_f_plot.pdf"
plot "cfd_f_data.txt" using 1:2 title "central finite differences on f"
