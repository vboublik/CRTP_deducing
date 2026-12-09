#!/usr/bin/env bash
# ===== Lexi: один редактор, чотири механізми побудови колекцій =====
# Запуск з цієї папки:  bash build.sh      (CXX=clang++ bash build.sh)
cd "$(dirname "$0")"
CXX=${CXX:-g++}
run() { echo; echo "=== $1 ==="; $CXX -std=$2 -Wall "$1" -o "${1%.cpp}" && "./${1%.cpp}"; rm -f "${1%.cpp}"; }
run 1_virtual.cpp     c++20
run 2_static.cpp      c++23
run 3_variant.cpp     c++23
run 4_erasure_di.cpp  c++20

# Рефлексія C++26: лише якщо компілятор її підтримує (GCC 16.1+)
if echo 'int main(){}' | $CXX -std=c++26 -freflection -x c++ - -o /dev/null 2>/dev/null; then
    echo; echo "=== 5_reflection.cpp ==="
    $CXX -std=c++26 -freflection 5_reflection.cpp -o 5_reflection && ./5_reflection; rm -f 5_reflection
else
    echo; echo "--- 5_reflection.cpp пропущено: $CXX не підтримує -freflection"
fi
