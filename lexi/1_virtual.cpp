// ===== Lexi, механізм 1: GoF — віртуальна ієрархія, Компонувальник, Відвідувач =====
// Відправна точка книги банди чотирьох: гліфи — ієрархія, рядок — віртуальна
// колекція, нова операція — класичний Відвідувач з подвійною диспетчеризацією.
// Збирання: C++20.
#include "document_text.h"
#include <memory>
#include <stdexcept>

struct Char; struct Image; struct Row;

struct Visitor {                                    // нова операція = новий Visitor
    virtual ~Visitor() = default;
    virtual void visit(const Char&)  = 0;
    virtual void visit(const Image&) = 0;
    virtual void visit(const Row&)   = 0;            // новий гліф = нова функція тут і в кожному Visitor
};

struct Glyph {
    virtual ~Glyph() = default;
    virtual void draw() const = 0;                   // операція 1
    virtual void accept(Visitor&) const = 0;
};

struct Char : Glyph {
    char c;
    explicit Char(char c) : c(c) {}
    void draw() const override { std::cout << c; }
    void accept(Visitor& v) const override { v.visit(*this); }
};
struct Image : Glyph {
    void draw() const override { std::cout << "[#]"; }
    void accept(Visitor& v) const override { v.visit(*this); }
};
struct Row : Glyph {
    std::vector<std::unique_ptr<Glyph>> children;   // віртуальна колекція (Компонувальник)
    void draw() const override {
        std::cout << '(';
        for (const auto& g : children) g->draw();
        std::cout << ')';
    }
    void accept(Visitor& v) const override { v.visit(*this); }
};

struct TextCollector : Visitor {                    // операція 2: текст для перевірки орфографії
    std::string text;
    void visit(const Char& c) override  { text += c.c; }
    void visit(const Image&) override   { text += ' '; }
    void visit(const Row& r) override   { for (const auto& g : r.children) g->accept(*this); text += ' '; }
};

// Корінь композиції: дані часу виконання -> дерево гліфів
std::unique_ptr<Glyph> build(const Node& n) {
    switch (n.kind) {
    case Node::Kind::Char: return std::make_unique<Char>(n.ch);
    case Node::Kind::Embed:
        if (n.name == "img") return std::make_unique<Image>();
        throw std::runtime_error("unknown object: " + n.name);
    case Node::Kind::Row: {
        auto row = std::make_unique<Row>();
        for (const auto& k : n.kids) row->children.push_back(build(k));
        return row;
    }
    }
    return nullptr;
}

int main() {
    auto doc = build(load_document(sample));
    doc->draw(); std::cout << '\n';
    TextCollector tc;
    doc->accept(tc);
    spell_report(tc.text);
}
