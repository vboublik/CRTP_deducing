// ===== Lexi, механізм 5: рефлексія C++26 (P2996) =====
// Перелік вбудованих об'єктів і реєстр фабрик генерує рефлексія з простору
// імен embedded: новий об'єкт — лише нове оголошення в ньому, без правок
// у переліку типів variant і в реєстрі.
// Але тип Glyph усе одно змінюється: перекомпіляція лишається.
// Рефлексія знижує ціну редагування, а не перекомпіляції.
//
// Збирання: GCC 16.1+   g++ -std=c++26 -freflection 5_reflection.cpp
//           Clang (форк Bloomberg, clang-p2996):
//           clang++ -std=c++26 -freflection -fexpansion-statements -stdlib=libc++ 5_reflection.cpp
// Перевірено: GCC 16.1 (MSYS2 UCRT64), -std=c++26 -freflection.
#include "document_text.h"
#include <functional>
#include <map>
#include <meta>
#include <variant>

struct Char {
    char c;
    void draw() const { std::cout << c; }
    std::string text() const { return std::string(1, c); }
};

namespace embedded {                 // новий вбудований об'єкт: лише нове оголошення тут
    struct Image {
        void draw() const { std::cout << "[#]"; }
        std::string text() const { return " "; }
    };
    struct Table {
        void draw() const { std::cout << "[T]"; }
        std::string text() const { return " "; }
    };
}

struct Row;

// Перелік вбудованих об'єктів збирає рефлексія
consteval std::vector<std::meta::info> embedded_types() {
    std::vector<std::meta::info> v;
    for (auto m : std::meta::members_of(^^embedded, std::meta::access_context::current()))
        if (std::meta::is_type(m)) v.push_back(m);
    return v;
}

// Повний перелік гліфів: Char, усі вбудовані, Row
consteval std::vector<std::meta::info> glyph_types() {
    std::vector<std::meta::info> v{ ^^Char };
    for (auto t : embedded_types()) v.push_back(t);
    v.push_back(^^Row);
    return v;
}

// Закрита сума, перелік якої ніхто не пише вручну
using Glyph = typename [: std::meta::substitute(^^std::variant, glyph_types()) :];

struct Row {
    std::vector<Glyph> children;
    void draw() const {
        std::cout << '(';
        for (const auto& g : children) std::visit([](const auto& x) { x.draw(); }, g);
        std::cout << ')';
    }
    std::string text() const {
        std::string s;
        for (const auto& g : children) s += std::visit([](const auto& x) { return x.text(); }, g);
        return s + ' ';
    }
};

// Реєстр фабрик теж генерується: ключ — ім'я типу
using Registry = std::map<std::string, std::function<Glyph()>>;

Registry make_registry() {
    Registry reg;
    template for (constexpr auto t : std::define_static_array(embedded_types())) {
        reg[std::define_static_string(std::meta::identifier_of(t))] =
            [] { return Glyph{ typename [: t :]{} }; };
    }
    return reg;
}

// Корінь композиції: той самий, що в 4_erasure_di.cpp, але реєстр не написано вручну
Glyph build(const Node& n, const Registry& reg) {
    switch (n.kind) {
    case Node::Kind::Char:  return Char{ n.ch };
    case Node::Kind::Embed: return reg.at(n.name)();
    case Node::Kind::Row: {
        Row row;
        for (const auto& k : n.kids) row.children.push_back(build(k, reg));
        return row;
    }
    }
    return Row{};
}

int main() {
    std::cout << "glyph types:";
    template for (constexpr auto t : std::define_static_array(glyph_types()))
        std::cout << ' ' << std::define_static_string(std::meta::identifier_of(t));
    std::cout << '\n';

    const Registry reg = make_registry();
    Glyph doc = build(load_document("Helo (wrld [Image]) again [Table]"), reg);
    std::visit([](const auto& x) { x.draw(); }, doc);
    std::cout << '\n';
    spell_report(std::visit([](const auto& x) { return x.text(); }, doc));
}
