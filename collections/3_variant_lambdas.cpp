// ===== Розділ 4: лямбди як гілки операції над закритою сумою =====
// overloaded, злиття наборів гілок (аналог Garrigue, FOSE 2000),
// узагальнена операція над будь-якою сумою, вкладення меншої суми в більшу.
// З -DSHOW_ERRORS: пропущена гілка — помилка компіляції.
// Збирання: C++20.
#include <iostream>
#include <variant>
#include <vector>

template <typename... Ls> struct overloaded : Ls... { using Ls::operator()...; };

struct PdfReport  { void generate() const { std::cout << "PDF ";  } };
struct HtmlReport { void generate() const { std::cout << "HTML "; } };
struct CsvReport  { void generate() const { std::cout << "CSV ";  } };
struct XmlReport  { void generate() const { std::cout << "XML ";  } };

using Report = std::variant<PdfReport, HtmlReport, CsvReport>;

// "Відкритість" на рівні вихідного коду: шаблон над пакетом приймає будь-яку суму.
// Кожна інстанціація — окрема скомпільована функція.
template <typename... Ts>
void run_all(const std::vector<std::variant<Ts...>>& v) {
    for (const auto& r : v) std::visit([](const auto& x) { x.generate(); }, r);
    std::cout << '\n';
}

// Вкладення меншої суми в більшу: вручну, з копіюванням значення.
using Report4 = std::variant<PdfReport, HtmlReport, CsvReport, XmlReport>;
Report4 widen(const Report& r) {
    return std::visit([](const auto& x) -> Report4 { return x; }, r);
}

int main() {
    std::vector<Report> reports{ PdfReport{}, CsvReport{}, HtmlReport{} };

    // 1. Операція як набір лямбд
    auto validate = overloaded{
        [](const PdfReport&)  { return true; },
        [](const HtmlReport&) { return true; },
        [](const CsvReport&)  { return false; } };
    for (const auto& r : reports) std::cout << std::visit(validate, r) << ' ';
    std::cout << '\n';

    // 2. Злиття наборів гілок успадкуванням
    auto text  = overloaded{ [](const PdfReport&)  { return "pdf"; },
                             [](const HtmlReport&) { return "html"; } };
    auto table = overloaded{ [](const CsvReport&)  { return "csv"; } };
    auto name  = overloaded{ text, table };
    for (const auto& r : reports) std::cout << std::visit(name, r) << ' ';
    std::cout << '\n';

    // 3. Узагальнена операція: новий тип не потребує змін у run_all
    run_all(reports);
    run_all(std::vector<Report4>{ XmlReport{}, PdfReport{} });

    // 4. Вкладення Report -> Report4
    std::vector<Report4> wider;
    for (const auto& r : reports) wider.push_back(widen(r));
    wider.push_back(XmlReport{});
    run_all(wider);

#ifdef SHOW_ERRORS
    // Пропущена гілка CsvReport: закритість суми гарантує повноту відвідувача
    std::visit(overloaded{ [](const PdfReport&) {}, [](const HtmlReport&) {} }, reports[0]);
#endif
}
