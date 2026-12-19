#!/bin/zsh
# Đối chiếu lời giải với trâu trên test ngẫu nhiên.
#   tools/stress.sh <thư mục bài> [số test=300] [sub ép chạy, vd sub5]
# Thư mục bài có: <TEN>.cpp (lời giải), trau.cpp (trâu), sinh.cpp (sinh test, nhận seed),
# và tuỳ chọn checker.cpp (khi bài có nhiều đáp án: ./checker input out_sol out_trau, trả 0 nếu đúng).
set -e
D=${1:?thu muc bai}; T=${2:-300}; F=${3:-}
CXX=${CXX:-g++-16}; FLAGS=(-std=c++17 -O2 -w)
B=$(mktemp -d); trap 'rm -rf $B' EXIT
SOL=$(ls $D/*.cpp | grep -vE '/(trau|sinh|checker)\.cpp$' | head -1)
if [ -n "$F" ]; then $CXX $FLAGS -DFORCE=$F $SOL -o $B/sol; else $CXX $FLAGS $SOL -o $B/sol; fi; $CXX $FLAGS $D/trau.cpp -o $B/trau; $CXX $FLAGS $D/sinh.cpp -o $B/sinh
[ -f $D/checker.cpp ] && $CXX $FLAGS $D/checker.cpp -o $B/chk
for i in $(seq 1 $T); do
  $B/sinh $i > $B/in
  ( cd $B && ./sol < in > o1 ) ; ( cd $B && ./trau < in > o2 )
  if [ -f $B/chk ]; then ok=$($B/chk $B/in $B/o1 $B/o2 >/dev/null 2>&1 && echo 1 || echo 0)
  else ok=$(diff -wq $B/o1 $B/o2 >/dev/null && echo 1 || echo 0); fi
  if [ $ok = 0 ]; then echo "SAI test $i"; echo "--- input"; head -c 800 $B/in; echo "--- sol"; head -c 400 $B/o1; echo "--- trau"; head -c 400 $B/o2; exit 1; fi
done
echo "OK $T test: $(basename $D) ${F:-auto}"
