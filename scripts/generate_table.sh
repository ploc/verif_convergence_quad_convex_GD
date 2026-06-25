#!/bin/bash

prefix="$1"

# Collect input files
if [ $# -eq 0 ]; then
    files=(*.run)
elif [ -d "$1" ]; then
    files=("$1"/*.run)
else
    files=( "${prefix}"*.run )
fi

for i in "${files[@]}"; do
    dir=$(dirname "$i")
    f="$dir/$(basename "$i" .run)"
    preamble=`cat "$f.txt"`
    proved1=$(grep Proved $f.main.log | sed "s/.*:[ ]*//;s/\([0-9]*\) \/ \([0-9]*\)/\1/")
    total1=$(grep Proved $f.main.log | sed "s/.*:[ ]*//;s/\([0-9]*\) \/ \([0-9]*\)/\2/")
    time1=`grep user $f.main.time | sed "s/user[^0-9]*//;s/^0m//"`
    proved2=`grep Proved $f.onestep.log | sed "s/.*:[ ]*//;s/\([0-9]*\) \/ \([0-9]*\)/\1/"`
    total2=`grep Proved $f.onestep.log | sed "s/.*:[ ]*//;s/\([0-9]*\) \/ \([0-9]*\)/\2/"`
    time2=`grep user $f.onestep.time | sed "s/user[^0-9]*//;s/^0m//"`
    proved=$((proved1 + proved2))
    total=$((total1 + total2))
    echo $f \& $preamble \& ${proved} / ${total} \& ${time2} \&  ${time1} \\\\
done
