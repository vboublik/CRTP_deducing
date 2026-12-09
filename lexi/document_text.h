// ===== Lexi: спільна частина всіх прикладів =====
// Текстовий формат документа: літери, вбудовані об'єкти [ім'я], вкладені рядки ( ... ).
// Розбір дає нейтральне дерево Node; кожен механізм перетворює його на власну
// колекцію гліфів у своєму корені композиції.
#pragma once
#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Node {
    enum class Kind { Char, Embed, Row } kind;
    char ch = 0;                 // для Char
    std::string name{};          // для Embed: "img", "tbl", ...
    std::vector<Node> kids{};    // для Row
};

inline Node parse_row(const std::string& s, std::size_t& i) {
    Node row{ Node::Kind::Row };
    while (i < s.size() && s[i] != ')') {
        if (s[i] == '(') { ++i; row.kids.push_back(parse_row(s, i)); ++i; }
        else if (s[i] == '[') {
            auto j = s.find(']', i);
            row.kids.push_back({ Node::Kind::Embed, 0, s.substr(i + 1, j - i - 1) });
            i = j + 1;
        }
        else row.kids.push_back({ Node::Kind::Char, s[i++] });
    }
    return row;
}

inline Node load_document(const std::string& text) {   // дані часу виконання
    std::size_t i = 0;
    return parse_row(text, i);
}

inline const std::string sample = "Helo (wrld [img]) again";

// Друга наскрізна операція спирається на цю перевірку: слова з тексту документа.
inline void spell_report(const std::string& text) {
    static const std::set<std::string> dict{ "hello", "world", "again" };
    std::string w;
    auto flush = [&] {
        if (w.empty()) return;
        std::string low;
        for (char c : w) low += char(std::tolower((unsigned char)c));
        if (!dict.count(low)) std::cout << "  ? " << w << '\n';
        w.clear();
    };
    for (char c : text) if (std::isalpha((unsigned char)c)) w += c; else flush();
    flush();
}
