reset
set encoding utf8
set terminal pngcairo size 1800,1400 font "Sans,16"

# Colunas de solucao.dat e exata.dat: x, y, u.
ue(x,y) = exp(x)*sin(y)
stats "solucao.dat" using ($3-ue($1,$2)) name "D" nooutput
nos = int(sqrt(D_records) + 0.5)
rms = sqrt(D_mean**2 + D_stddev**2)
print sprintf("RMS em todos os nós = %.10e", rms)
print sprintf("Diferença média (numérica - exata) = %.10e", D_mean)
print sprintf("RMS após descontar a diferença média = %.10e", D_stddev)

stats "solucao.dat" using (($1==0 && $2==0) ? $3 : 1/0) name "ORIG" nooutput
if (exists("ORIG_mean")) print sprintf("Valor numérico em (0,0) = %.10e", ORIG_mean)

# Escala comum para as alturas e cores das duas soluções.
stats "solucao.dat" using 3 name "NUM" nooutput
stats "exata.dat" using 3 name "EXA" nooutput
zmin = (NUM_min < EXA_min ? NUM_min : EXA_min)
zmax = (NUM_max > EXA_max ? NUM_max : EXA_max)
stats "contorno.dat" using 3 name "FLUXO" nooutput

set xrange [0:1]
set yrange [0:1]
set zrange [zmin:zmax]
set cbrange [zmin:zmax]

set xtics 0.2
set ytics 0.2
set ztics 0.5
set cbtics 1
set xlabel "x"
set ylabel "y"
set zlabel "u(x,y)"
set view 62,325,1,0.9
set xyplane at 0
set pm3d at s depthorder
set palette defined (0 "#440154", 0.25 "#3b528b", 0.5 "#21918c", 0.75 "#5ec962", 1 "#fde725")
unset colorbox
unset key

set output "jacobi2.png"
set multiplot layout 2,2 rowsfirst

set title sprintf("Solução numérica de Jacobi - Ponto Fixo MELHORADO \nMalha: %d × %d nós     RMS corrigido = %.3e", nos, nos, D_stddev)
splot "solucao.dat" using 1:2:3 with pm3d

set title "Solução exata\nu(x,y) = exp(x) sin(y)"
splot "exata.dat" using 1:2:3 with pm3d

set title "Termo fonte\nf(x,y) = 0"
set zlabel "f(x,y)"
set zrange [0:1]
set cbrange [0:1]
splot "fonte.dat" using 1:2:3 with pm3d

unset pm3d
set title "Contorno da solução exata\nCor: fluxo normal exterior g"
set zlabel "u(x,y)"

set zrange [zmin:zmax]
lim_fluxo = (abs(FLUXO_min) > abs(FLUXO_max) ? abs(FLUXO_min) : abs(FLUXO_max))
set cbrange [-lim_fluxo:lim_fluxo]
set colorbox
set cblabel "Fluxo normal g"

set palette defined (0 "#2166ac", 0.5 "#e2e2e2", 1 "#b2182b")
splot for [lado=0:3] "contorno.dat" index lado using 1:2:(ue($1,$2)):3 with lines lw 5 lc palette notitle

unset multiplot
unset output
