// ===== Lexi, механізм 2: статична побудова — deducing this і кортеж =====
// Документ статично не зібрати: його склад — дані часу виконання (розділ 3 статті).
// Але в редакторі є колекції, склад яких відомий під час компіляції:
// конвеєр проходів форматування і панель інструментів.
// Збирання: C++23 (deducing this).
#include "document_text.h"
#include <tuple>

// Прохід форматування: спільна база з deducing this, без virtual
struct Pass {
    void apply(this const auto& self, std::string& text) {
        std::cout << "  " << self.name() << '\n';
        self.run(text);
    }
};
struct CollapseSpaces : Pass {
    const char* name() const { return "collapse spaces"; }
    void run(std::string& t) const {
        std::string out;
        for (char c : t) if (!(c == ' ' && !out.empty() && out.back() == ' ')) out += c;
        t = out;
    }
};
struct Capitalize : Pass {
    const char* name() const { return "capitalize"; }
    void run(std::string& t) const { if (!t.empty()) t[0] = char(std::toupper((unsigned char)t[0])); }
};
struct SpellCheck : Pass {
    const char* name() const { return "spell check"; }
    void run(std::string& t) const { spell_report(t); }
};

// Конвеєр: склад фіксує корінь композиції під час компіляції
template <typename... Passes>
struct Pipeline {
    std::tuple<Passes...> passes_;
    explicit Pipeline(Passes... p) : passes_(p...) {}
    void run(std::string& text) const {
        std::apply([&](const auto&... p) { (p.apply(text), ...); }, passes_);
    }
};

// Панель інструментів: кортеж дій (лямбд)
template <typename... Actions>
struct Toolbar {
    std::tuple<Actions...> actions_;
    explicit Toolbar(Actions... a) : actions_(a...) {}
    void click_all() const { std::apply([](const auto&... f) { (f(), ...); }, actions_); }
};

int main() {
    std::string text = "helo   wrld  again";

    // Корінь композиції: тип Pipeline<CollapseSpaces, Capitalize, SpellCheck> і є склад
    Pipeline pipeline{ CollapseSpaces{}, Capitalize{}, SpellCheck{} };
    pipeline.run(text);
    std::cout << text << '\n';

    Toolbar toolbar{ [] { std::cout << "[Bold] "; },
                     [] { std::cout << "[Italic] "; },
                     [] { std::cout << "[Undo]\n"; } };
    toolbar.click_all();

    // std::tuple< ? ? ? > glyphs = load_document(sample);   // неможливо: склад — дані часу виконання
}
