// ===== Розділ 10: впорскування колекції (dependency injection) =====
// Сервіс не знає, як зібрано колекцію: це вирішує корінь композиції
// (composition root) у main(). Чотири корені: кортеж, variant,
// віртуальна колекція, стирання типів. Збирання: C++20.

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

// ---------- учасники: звичайні типи без спільної бази ----------
struct PdfReport  { void generate() const { std::cout << "PDF ";  } };
struct HtmlReport { void generate() const { std::cout << "HTML "; } };
struct CsvReport  { void generate() const { std::cout << "CSV ";  } };
struct XmlReport  { void generate() const { std::cout << "XML ";  } };   // новий тип

// ---------- динамічна база для класичного впорскування через інтерфейс ----------
struct IReport {
    virtual ~IReport() = default;
    virtual void generate() const = 0;
};
template <typename T>
struct AsVirtual final : IReport, T {                 // адаптер: T -> IReport
    void generate() const override { T::generate(); }
};

// ---------- стирання типів ----------
template <typename T>
concept Report = requires(const T& r) { r.generate(); };

class AnyReport {
    struct Concept {
        virtual ~Concept() = default;
        virtual void generate() const = 0;
    };
    template <Report T>
    struct Model final : Concept {
        T data;
        explicit Model(T v) : data(std::move(v)) {}
        void generate() const override { data.generate(); }
    };
    std::unique_ptr<Concept> self;
public:
    template <Report T>
    AnyReport(T r) : self(std::make_unique<Model<T>>(std::move(r))) {}
    void generate() const { self->generate(); }
};

// ---------- обхід будь-якої колекції ----------
template <typename... Ts>                                     // добуток: склад фіксований
void for_each_report(const std::tuple<Ts...>& t) {
    std::apply([](const auto&... r) { (r.generate(), ...); }, t);
}
template <typename... Ts>                                     // закрита сума
void for_each_report(const std::vector<std::variant<Ts...>>& v) {
    for (const auto& r : v) std::visit([](const auto& x) { x.generate(); }, r);
}
inline void for_each_report(const std::vector<std::unique_ptr<IReport>>& v) {
    for (const auto& r : v) r->generate();                     // віртуальна колекція
}
inline void for_each_report(const std::vector<AnyReport>& v) {
    for (const auto& r : v) r.generate();                      // стирання типів
}

// ---------- сервіс: залежність впорскується через конструктор ----------
template <typename Collection>
class ReportService {
    Collection reports_;
public:
    explicit ReportService(Collection c) : reports_(std::move(c)) {}
    void publish() const { for_each_report(reports_); std::cout << '\n'; }
};

// ---------- реєстр фабрик: те, що робить DI-контейнер під час виконання ----------
template <typename Elem>
using Registry = std::map<std::string, std::function<Elem()>>;

template <typename Elem>
std::vector<Elem> compose(const Registry<Elem>& reg, const std::vector<std::string>& names) {
    std::vector<Elem> out;
    for (const auto& n : names) out.push_back(reg.at(n)());
    return out;
}

std::vector<std::string> read_user_choice() { return { "pdf", "xml", "csv", "pdf" }; }

int main() {
    // 1. Статичне впорскування: типи і склад відомі під час компіляції.
    ReportService s1{ std::tuple{ PdfReport{}, HtmlReport{}, CsvReport{} } };
    s1.publish();

    // 2-4. Динамічне впорскування: склад визначає конфігурація.
    const auto names = read_user_choice();

    // 2. Закрита сума: новий тип XmlReport вимагає змінити перелік типів.
    //    Змінюється сам тип ReportV, а з ним ReportService<std::vector<ReportV>>
    //    і все, що з ним скомпільовано (розділ 8). У прикладах 3 і 4 новий тип
    //    теж потребує рядка в реєстрі, але змінюються лише дані, не типи.
    // було:
    // using ReportV = std::variant<PdfReport, HtmlReport, CsvReport>;
    using ReportV = std::variant<PdfReport, HtmlReport, CsvReport, XmlReport>;   // змінено: + XmlReport
    Registry<ReportV> rv{
        { "pdf",  [] { return ReportV{ PdfReport{} };  } },
        { "html", [] { return ReportV{ HtmlReport{} }; } },
        { "csv",  [] { return ReportV{ CsvReport{} };  } },
        { "xml",  [] { return ReportV{ XmlReport{} };  } } };       // додано
    ReportService s2{ compose(rv, names) };
    s2.publish();

    // 3. Класичне впорскування через інтерфейс: новий тип лише реєструється.
    using ReportP = std::unique_ptr<IReport>;
    Registry<ReportP> rp{
        { "pdf",  [] { return ReportP{ std::make_unique<AsVirtual<PdfReport>>() };  } },
        { "html", [] { return ReportP{ std::make_unique<AsVirtual<HtmlReport>>() }; } },
        { "csv",  [] { return ReportP{ std::make_unique<AsVirtual<CsvReport>>() };  } },
        { "xml",  [] { return ReportP{ std::make_unique<AsVirtual<XmlReport>>() };  } } };   // додано
    ReportService s3{ compose(rp, names) };
    s3.publish();

    // 4. Стирання типів: те саме без спільної бази в учасників.
    Registry<AnyReport> ra{
        { "pdf",  [] { return AnyReport{ PdfReport{} };  } },
        { "html", [] { return AnyReport{ HtmlReport{} }; } },
        { "csv",  [] { return AnyReport{ CsvReport{} };  } },
        { "xml",  [] { return AnyReport{ XmlReport{} };  } } };     // додано
    ReportService s4{ compose(ra, names) };
    s4.publish();
}
