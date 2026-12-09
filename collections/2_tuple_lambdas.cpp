// ===== Розділ 2: кортеж об'єктів і кортеж лямбд =====
// Кортеж лямбд — статичний двійник std::function (розділ 6):
// учасникам не потрібні ні база, ні спільна назва методу,
// але інтерфейс зводиться до однієї операції operator().
// Збирання: C++20.
#include <iostream>
#include <tuple>

struct PdfReport  { void generate() const { std::cout << "PDF report\n"; } };
struct HtmlReport { void generate() const { std::cout << "HTML report\n"; } };
struct CsvReport  { void generate() const { std::cout << "CSV report\n"; } };

namespace objects {                       // учасники — об'єкти з generate()
template <typename... Reports>
struct Runner {
    std::tuple<Reports...> reports_;
    explicit Runner(Reports... reports) : reports_(reports...) {}
    void run_all() { std::apply([](auto&... r) { (r.generate(), ...); }, reports_); }
};
}

namespace actions {                       // учасники — дії (замикання)
template <typename... Actions>
struct Runner {
    std::tuple<Actions...> actions_;
    explicit Runner(Actions... a) : actions_(a...) {}
    void run_all() { std::apply([](auto&... f) { (f(), ...); }, actions_); }
};
}

int main() {
    objects::Runner r1{ PdfReport{}, HtmlReport{}, CsvReport{} };
    r1.run_all();

    actions::Runner r2{ [] { std::cout << "PDF\n"; },
                        [] { std::cout << "HTML\n"; },
                        [] { std::cout << "CSV\n"; } };
    r2.run_all();

    // Лямбда як адаптер: учасники з різними назвами методів
    struct LegacyPdf  { void render_pdf()    const { std::cout << "legacy PDF\n"; } };
    struct LegacyHtml { void generate_html() const { std::cout << "legacy HTML\n"; } };
    LegacyPdf lp; LegacyHtml lh;
    actions::Runner r3{ [&] { lp.render_pdf(); }, [&] { lh.generate_html(); } };
    r3.run_all();
}
