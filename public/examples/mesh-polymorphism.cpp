// One square. Four fixed nodes. Each row lists one cell counterclockwise.
// 3 ---- 2       Build: c++ -std=c++20 mesh-polymorphism.cpp -o mesh
// |      |       Try:   echo g a g b g q g x | ./mesh
// 0 ---- 1
#include <concepts>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <variant>
#include <vector>

using Mesh = std::vector<std::vector<int>>;

struct Quad {
    Mesh operator()() const { return {{0, 1, 2, 3}}; }
};

struct Split {
    bool flip = false;
    Mesh operator()() const {
        if (flip) return {{0, 1, 3}, {1, 2, 3}};
        return {{0, 1, 2}, {0, 2, 3}};
    }
};

std::string_view name(const Quad&)  { return "quad"; }
std::string_view name(const Split&) { return "split"; }

template<class T>
concept Generator = requires(const T& g) {
    { g() } -> std::same_as<Mesh>;
};

template<Generator G>
Mesh run(const G& g) {
    return g();
}

// CRTP adds a common member function to the derived type.
template<class Derived>
struct CountCells {
    std::size_t count() const {
        const auto& self = static_cast<const Derived&>(*this);
        return self().size();
    }
};

struct CountedSplit : CountCells<CountedSplit> {
    Mesh operator()() const { return Split{}(); }
};

struct Mesher {
    virtual ~Mesher() = default;
    virtual Mesh generate() const = 0;
};

struct QuadMesher final : Mesher {
    Mesh generate() const override { return Quad{}(); }
};

struct TriMesher final : Mesher {
    bool flip;
    explicit TriMesher(bool f) : flip(f) {}
    Mesh generate() const override { return Split{flip}(); }
};

Mesh viaVirtual(const Mesher& m) {
    return m.generate();
}

Mesh cut(bool flip) { return Split{flip}(); }

using Choice = std::variant<Quad, Split>;
Mesh viaVariant(const Choice& choice) {
    return std::visit([](const auto& rule) {
        return run(rule);
    }, choice);
}

void check(bool ok) {
    if (!ok) throw std::logic_error("wrong connectivity");
}

void selfTest() {
    const Mesh q{{0, 1, 2, 3}};
    const Mesh a{{0, 1, 2}, {0, 2, 3}};
    const Mesh b{{0, 1, 3}, {1, 2, 3}};
    static_assert(Generator<Quad> && Generator<Split>);
    static_assert(!Generator<int>);
    check(name(Quad{}) == "quad" && name(Split{}) == "split");
    check(run(Quad{}) == q && run(Split{}) == a);
    check(CountedSplit{}.count() == 2);

    Mesh (*fn)(bool) = &cut;
    check(fn(false) == a && fn(true) == b);
    std::function<Mesh()> job = Quad{};
    check(job() == q);
    job = Split{true};
    check(job() == b);

    bool flip = false;
    std::function<Mesh()> snapshot = Split{flip};
    std::function<Mesh()> live = [&flip] { return Split{flip}(); };
    flip = true;
    check(snapshot() == a && live() == b);

    Choice choice = Quad{};
    check(viaVariant(choice) == q);
    choice = Split{false};
    check(viaVariant(choice) == a);
    choice = Split{true};
    check(viaVariant(choice) == b);
    check(viaVirtual(QuadMesher{}) == q);
    check(viaVirtual(TriMesher{false}) == a);
    check(viaVirtual(TriMesher{true}) == b);
}

void print(const Mesh& mesh) {
    for (const auto& cell : mesh) {
        std::cout << '[';
        bool first = true;
        for (int node : cell) {
            if (!first) std::cout << ' ';
            std::cout << node;
            first = false;
        }
        std::cout << ']';
    }
    std::cout << '\n';
}

int main() {
    selfTest();
    QuadMesher quad;
    TriMesher a{false}, b{true};
    const Mesher* current = &quad; // The three objects outlive the loop.
    std::cout << "q: quad | a: 0-2 | b: 1-3 | g: generate | x: exit\n";
    for (char key; std::cin >> key;) {
        switch (key) {
        case 'q': current = &quad; break;
        case 'a': current = &a; break;
        case 'b': current = &b; break;
        case 'g': print(viaVirtual(*current)); break;
        case 'x': return 0;
        default: std::cout << "Choose q, a, b, g or x.\n";
        }
    }
}
