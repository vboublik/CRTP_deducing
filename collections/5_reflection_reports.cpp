// ===== Розділи 7.4, 10: рефлексія C++26 і корінь композиції =====
// Той самий сервіс і ті самі чотири корені композиції, що в 4_di_reports.cpp,
// але перелік типів, кортеж і всі реєстри фабрик генерує рефлексія з простору
// імен reports. Новий звіт — лише оголошення в reports, в усіх чотирьох коренях.
//
// Що лишається різним: тип колекції. Для tuple і variant новий звіт змінює
// тип колекції (а отже, і ReportService<...>) — потрібна перекомпіляція.
// Для віртуальної колекції і AnyReport тип колекції той самий.
// Рефлексія вирівнює ціну редагування, але не ціну перекомпіляції.
//
// Збирання: GCC 16.1+   g++ -std=c++26 -freflection 5_reflection_reports.cpp
// Перевірено: GCC 16.1 (MSYS2 UCRT64), зокрема з доданим TxtReport.
#include <cctype>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <meta>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

// ---------- учасники: новий звіт — лише оголошення тут ----------
namespace reports {
    struct PdfReport  { void generate() const { std::cout << "PDF ";  } };
    struct HtmlReport { void generate() const { std::cout << "HTML "; } };
    struct CsvReport  { void generate() const { std::cout << "CSV ";  } };
    struct XmlReport  { void generate() const { std::cout << "XML ";  } };
}

// ---------- перелік звітів збирає рефлексія ----------
consteval std::vector<std::meta::info> report_types() {
    std::vector<std::meta::info> v;
    for (auto m : std::meta::members_of(^^reports, std::meta::access_context::current()))
        if (std::meta::is_type(m)) v.push_back(m);
    return v;
}

// Ключ реєстру з імені типу: "PdfReport" -> "pdf"
std::string key_of(std::string name) {
    if (name.ends_with("Report")) name.resize(name.size() - 6);
    for (char& c : name) c = char(std::tolower((unsigned char)c));
    return name;
}

// ---------- динамічна база і адаптер (як у 4_di_reports.cpp) ----------
struct IReport {
    virtual ~IReport() = default;
    virtual void generate() const = 0;
};
template <typename T>
struct AsVirtual final : IReport, T {
    void generate() const override { T::generate(); }
};

// ---------- стирання типів (як у розділі 5) ----------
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
template <typename... Ts>
void for_each_report(const std::tuple<Ts...>& t) {
    std::apply([](const auto&... r) { (r.generate(), ...); }, t);
}
template <typename... Ts>
void for_each_report(const std::vector<std::variant<Ts...>>& v) {
    for (const auto& r : v) std::visit([](const auto& x) { x.generate(); }, r);
}
inline void for_each_report(const std::vector<std::unique_ptr<IReport>>& v) {
    for (const auto& r : v) r->generate();
}
inline void for_each_report(const std::vector<AnyReport>& v) {
    for (const auto& r : v) r.generate();
}

// ---------- сервіс: колекцію впроваджують через конструктор ----------
template <typename Collection>
class ReportService {
    Collection reports_;
public:
    explicit ReportService(Collection c) : reports_(std::move(c)) {}
    void publish() const { for_each_report(reports_); std::cout << '\n'; }
};

// ---------- реєстр фабрик, згенерований рефлексією ----------
template <typename Elem>
using Registry = std::map<std::string, std::function<Elem()>>;

// make — шаблонна лямбда []<typename T>() { ... }: як з типу T зробити елемент
template <typename Elem, typename Make>
Registry<Elem> make_registry(Make make) {
    Registry<Elem> reg;
    template for (constexpr auto t : std::define_static_array(report_types())) {
        reg[key_of(std::define_static_string(std::meta::identifier_of(t)))] =
            [make] { return make.template operator()<typename [: t :]>(); };
    }
    return reg;
}

template <typename Elem>
std::vector<Elem> compose(const Registry<Elem>& reg, const std::vector<std::string>& names) {
    std::vector<Elem> out;
    for (const auto& n : names) out.push_back(reg.at(n)());
    return out;
}

std::vector<std::string> read_user_choice() { return { "pdf", "xml", "csv", "pdf" }; }

// Тип колекції для tuple і variant теж генерує рефлексія
using AllReports = typename [: std::meta::substitute(^^std::tuple,   report_types()) :];
using ReportV    = typename [: std::meta::substitute(^^std::variant, report_types()) :];

int main() {
    std::cout << "report types:";
    template for (constexpr auto t : std::define_static_array(report_types()))
        std::cout << ' ' << key_of(std::define_static_string(std::meta::identifier_of(t)));
    std::cout << '\n';

    // 1. Статичний корінь: кортеж з усіх звітів; тип колекції = склад
    ReportService s1{ AllReports{} };
    s1.publish();

    const auto names = read_user_choice();

    // 2. Закрита сума: тип колекції залежить від переліку типів
    ReportService s2{ compose(make_registry<ReportV>(
        []<typename T>() { return ReportV{ T{} }; }), names) };
    s2.publish();

    // 3. Віртуальна колекція: тип колекції від переліку не залежить
    using ReportP = std::unique_ptr<IReport>;
    ReportService s3{ compose(make_registry<ReportP>(
        []<typename T>() { return ReportP{ std::make_unique<AsVirtual<T>>() }; }), names) };
    s3.publish();

    // 4. Стирання типів: те саме без спільної бази
    ReportService s4{ compose(make_registry<AnyReport>(
        []<typename T>() { return AnyReport{ T{} }; }), names) };
    s4.publish();
}
