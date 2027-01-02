#!/bin/bash

g++ -O3 main.cpp -o main
g++ -O3 brut.cpp -o brut
g++ -O3 gen.cpp -o gen

for ((i = 1; ; i++)) do
    echo $i | ./gen > in
    ./main < in > out_main
    ./brut < in > out_brut

    diff -w out_main out_brut || break

    echo "Test $i OK"
done

echo "Test $i WA"
echo "In:"
cat in
echo "Outmain"
cat out_main
echo "Outbrut"
cat out_brut
