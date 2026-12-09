#!/usr/bin/env bash
# ===== Колекції учасників патернів: від virtual до впорскування залежностей =====
# Запуск з цієї папки:  bash build.sh      (за замовчуванням g++; інакше CXX=clang++ bash build.sh)
cd "$(dirname "$0")"
CXX=${CXX:-g++}

run() { echo; echo "=== $1 ==="; $CXX -std=$2 $3 -Wall "$1" -o "${1%.cpp}" && "./${1%.cpp}"; }
fail() { echo; echo "--- $1 з -DSHOW_ERRORS (ОЧІКУВАНА ПОМИЛКА):"; $CXX -std=$2 -DSHOW_ERRORS -fsyntax-only "$1" 2>&1 | grep -E "error" | head -4; }

run  1_virtual_collection.cpp c++23
fail 1_virtual_collection.cpp c++23
run  2_tuple_lambdas.cpp      c++20
run  3_variant_lambdas.cpp    c++20
fail 3_variant_lambdas.cpp    c++20
run  4_di_reports.cpp         c++20

# Рефлексія C++26: лише якщо компілятор її підтримує (GCC 16.1+)
if echo 'int main(){}' | $CXX -std=c++26 -freflection -x c++ - -o /dev/null 2>/dev/null; then
    run 5_reflection_reports.cpp c++26 -freflection
else
    echo; echo "--- 5_reflection_reports.cpp пропущено: $CXX не підтримує -freflection"
fi
