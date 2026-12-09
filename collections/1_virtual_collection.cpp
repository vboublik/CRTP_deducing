// ===== Розділ 2: віртуальна колекція і втрата колекції в CRTP / deducing this =====
// Збирання: C++23 (deducing this). Clang 18+, GCC 14+, MSVC 19.32+.
// З -DSHOW_ERRORS компілятор показує, чому колекцію не зібрати статично.
#include <iostream>
#include <memory>
#include <vector>

// ---------- динамічний поліморфізм: Шаблонний метод ----------
struct IReport {
    void generate() { header(); body(); footer(); }
    virtual ~IReport() = default;
private:
    virtual void header() = 0;
    virtual void body() = 0;
    virtual void footer() = 0;
};
struct PdfReport : IReport {
    void header() override { std::cout << "PDF: header  "; }
    void body()   override { std::cout << "body  "; }
    void footer() override { std::cout << "footer\n"; }
};
struct HtmlReport : IReport {
    void header() override { std::cout << "HTML: header "; }
    void body()   override { std::cout << "body  "; }
    void footer() override { std::cout << "footer\n"; }
};

// ---------- CRTP ----------
namespace crtp {
template <typename D>
struct Report {
    void generate() { auto& d = static_cast<D&>(*this); d.header(); d.body(); d.footer(); }
};
struct PdfReport  : Report<PdfReport>  { void header() { std::cout << "CRTP PDF\n"; }  void body() {} void footer() {} };
struct HtmlReport : Report<HtmlReport> { void header() { std::cout << "CRTP HTML\n"; } void body() {} void footer() {} };
}

// ---------- deducing this (C++23) ----------
namespace dt {
struct Report {
    void generate(this auto& self) { self.header(); self.body(); self.footer(); }
};
struct PdfReport  : Report { void header() { std::cout << "DT PDF\n"; }  void body() {} void footer() {} };
struct HtmlReport : Report { void header() { std::cout << "DT HTML\n"; } void body() {} void footer() {} };
}

int main() {
    // Віртуальна колекція: спільна база дає спільний тип елемента,
    // склад формується під час виконання.
    std::vector<std::unique_ptr<IReport>> reports;
    reports.push_back(std::make_unique<PdfReport>());
    reports.push_back(std::make_unique<HtmlReport>());
    reports.push_back(std::make_unique<PdfReport>());
    for (auto& r : reports) r->generate();

    // Статичний поліморфізм працює для окремого об'єкта...
    crtp::PdfReport cp; crtp::HtmlReport ch;
    cp.generate(); ch.generate();
    dt::PdfReport dp; dt::HtmlReport dh;
    dp.generate(); dh.generate();          // self = dt::PdfReport&, dt::HtmlReport&

#ifdef SHOW_ERRORS
    // ...але не для колекції.
    // CRTP: Report<PdfReport> і Report<HtmlReport> — різні типи, спільного типу елемента немає.
    std::vector<crtp::Report<crtp::PdfReport>*> cv{ &cp, &ch };   // помилка: &ch має інший тип

    // deducing this: спільна база є, але self виводиться за статичним типом виразу.
    std::vector<dt::Report*> dv{ &dp, &dh };                      // компілюється
    for (auto r : dv) r->generate();                              // помилка: self = dt::Report&, у Report немає header()
#endif
}
