reset
set encoding utf8
set terminal pngcairo enhanced size 1700,740 font "Sans,16"
set output "convergencia2_multiplot.png"

# Colunas: N, h, RMS corrigido, ordem experimental.
dados = "ordem_convergencia2.dat"
set datafile missing "-"
set grid xtics ytics lc rgb "#d6dce2"
set multiplot layout 1,2 title "Estudo de convergência — fixação melhorada" font ",22"

set title "Erro em função do passo"
set xlabel "Passo da malha, h"
set ylabel "Erro RMS corrigido"
set logscale xy 10
set xrange [0.005:0.13]
set xtics ("0,00625" 0.00625, "0,0125" 0.0125, "0,025" 0.025, "0,05" 0.05, "0,1" 0.1)
set format y "10^{%L}"
set key top left
plot dados using 2:3 with linespoints lw 3 pt 7 ps 1.2 lc rgb "#9400d3" title "Erro numérico"

unset logscale
set title "Ordem de convergência"
set xlabel "Malha N"
set ylabel "Ordem de convergência p"
set logscale x 2
set xrange [8:200]
set xtics ("10" 10, "20" 20, "40" 40, "80" 80, "160" 160)
set yrange [0:2.5]
set format y "%g"
set ytics 0.5
set key bottom right
plot dados using 1:4 with linespoints lw 3 pt 7 ps 1.3 lc rgb "#2166AC" title "Ordem experimental", \
     2 with lines dt 2 lw 2 lc rgb "#E67E22" title "Ordem teórica (p = 2)"

unset multiplot
unset output
