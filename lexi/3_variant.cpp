// ===== Lexi, механізм 3: закрита сума гліфів, операції з лямбд =====
// Рекурсивний variant; операція — overloaded з лямбд; рекурсія через
// this auto self (C++23) замикається на ВЕСЬ злитий набір гілок —
// відкрита рекурсія, як у Garrigue (FOSE 2000).
// Збирання: C++23.
#include "document_text.h"
#include <stdexcept>
#include <variant>

template <typename... Ls> struct overloaded : Ls... { using Ls::operator()...; };

struct Char  { char c; };
struct Image {};
struct Row;
using Glyph = std::variant<Char, Image, Row>;       // новий гліф = зміна цього переліку
struct Row   { std::vector<Glyph> children; };      // колекція всередині закритої суми

// Два набори гілок окремо...
auto text_part = overloaded{
    [](const Char& c) { std::cout << c.c; },
    [](this const auto& self, const Row& r) -> void {   // self — увесь злитий відвідувач; тип повернення явно, бо рекурсія
        std::cout << '(';
        for (const auto& g : r.children) std::visit(self, g);
        std::cout << ')';
    } };
auto media_part = overloaded{
    [](const Image&) { std::cout << "[#]"; } };

// ...і їх злиття: операція 1
auto draw = overloaded{ text_part, media_part };

// Операція 2: нова операція — лише новий набір лямбд, гліфи незмінні
auto text_of = overloaded{
    [](const Char& c) { return std::string(1, c.c); },
    [](const Image&)  { return std::string(" "); },
    [](this const auto& self, const Row& r) -> std::string {
        std::string s;
        for (const auto& g : r.children) s += std::visit(self, g);
        return s + ' ';
    } };

// Корінь композиції: тип колекції залежить лише від переліку допустимих гліфів
Glyph build(const Node& n) {
    switch (n.kind) {
    case Node::Kind::Char: return Char{ n.ch };
    case Node::Kind::Embed:
        if (n.name == "img") return Image{};
        throw std::runtime_error("unknown object: " + n.name);
    case Node::Kind::Row: {
        Row row;
        for (const auto& k : n.kids) row.children.push_back(build(k));
        return row;
    }
    }
    return Row{};
}

int main() {
    Glyph doc = build(load_document(sample));
    std::visit(draw, doc); std::cout << '\n';
    spell_report(std::visit(text_of, doc));
}
