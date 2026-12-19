#!/bin/zsh
# Chạy lời giải trên test mẫu: tools/run_sample.sh <thư mục bài> <thư mục test: 1.inp 1.out ...>
D=${1:?}; S=${2:?}; CXX=${CXX:-g++-16}; B=$(mktemp -d); trap 'rm -rf $B' EXIT
SOL=$(ls $D/*.cpp | grep -vE '/(trau|sinh|checker)\.cpp$' | head -1)
$CXX -std=c++17 -O2 -w $SOL -o $B/sol 2>&1 | grep -m5 error; [ -x $B/sol ] || exit 1
for f in $S/*.inp(N); do
  ( cd $B && ./sol < $f > out ); if diff -wq $B/out ${f:r}.out >/dev/null; then echo "OK mau $(basename $f)"; else echo "SAI mau $(basename $f)"; head -5 $B/out; echo "  (dap an) $(head -3 ${f:r}.out)"; fi
done
