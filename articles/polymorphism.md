---
title: 一行代码背后的 C++ 多态
topic: C++
art: matrix
description: 给正方形换一条对角线，结果变了，函数却没换。用一个能动手试的网格例子理解 C++ 多态。
order: 13
date: "2026-12-28"
---

<script setup>
import MeshChoice from '../.vitepress/theme/MeshChoice.vue'
</script>

我以前理解虚函数，用的是这样一句话。用户在下拉框里选了一种算法，程序就知道该调用哪个函数。

后来我发现，这句话解释不了一个很简单的问题。下拉框里有三个选项，程序里究竟该有几个派生类？

## 三个选项，先猜一猜

给一个正方形的四个角编号。左下角为 0，沿逆时针方向依次是 1、2、3。现在给它划分网格，可以保留一个四边形，也可以沿两条对角线中的任意一条，把它分成两个三角形。

下面已经生成了一个四边形。先选「连接 0 和 2」，**先别点生成**，看看哪一行变了。然后点「生成网格」。再换成「连接 1 和 3」，重复一次。

<MeshChoice />

每对方括号代表一个单元，里面是沿逆时针排列的节点编号。四个节点始终没动，变化的是哪些节点组成一个单元。读图时也可以反过来验证，找出两组三角形共有的两个编号，就能知道画了哪条对角线。

注意两次切换的差别。

- 从四边形换成三角形，调用从 `QuadMesher::generate()` 变成了 `TriMesher::generate()`。
- 从一条对角线换成另一条，调用的仍然是 `TriMesher::generate()`。变的是对象里保存的 `flip`。

划分器在这里用了**三份对象、两种具体类型、一个调用入口**。如果以后要为这个程序加一个选项，得先弄清楚，变化的是算法，还是同一个算法的参数。

[查看完整 C++20 源码](https://github.com/lyfawesome/lyfawesome.github.io/blob/main/public/examples/mesh-polymorphism.cpp) · <a href="/examples/mesh-polymorphism.cpp" download="mesh-polymorphism.cpp">下载单文件示例</a>

页面用 Vue 演示选择与生成的过程。配套的 C++ 程序可以独立运行，计算同样的单元连接表。例子只处理这个正方形，省去了几何读取和网格质量检查。

## 把选择和执行分开

先看最直接的写法。界面保存了一个选项，用户每次点生成，程序就在这个地方做判断。

```cpp
if (choice == 0) return quad.generate();
if (choice == 1) return a.generate();
return b.generate();
```

假设选项只有这三个，而且只有这一个地方需要判断，我愿意保留这几行。把这段判断放进共同的函数，也能给多个按钮复用。

麻烦出在新增的「预览」和「取消」上。假如划分器还负责这两个动作，照这个写法，每个动作都得再判断一遍该找谁。于是把问题拆开。**选择时记住对象，执行时只管调用。**

```cpp
struct Mesher {
    virtual ~Mesher() = default;
    virtual Mesh generate() const = 0;
};

Mesh viaVirtual(const Mesher& m) {
    return m.generate();
}
```

`Mesh` 在示例中是 `std::vector<std::vector<int>>`。`Mesher` 是抽象基类。`viaVirtual` 只借用一个对象，既不创建它，也不负责销毁它。

再看两个派生类。下面的 `Quad` 和 `Split` 是计算单元连接表的两条规则，下一节会展开它们的代码。

```cpp
struct QuadMesher final : Mesher {
    Mesh generate() const override { return Quad{}(); }
};

struct TriMesher final : Mesher {
    bool flip;
    explicit TriMesher(bool f) : flip(f) {}
    Mesh generate() const override { return Split{flip}(); }
};
```

`override` 请编译器检查这个成员函数确实覆盖了基类中的虚函数。试着删掉其中一个 `generate()` 后面的 `const`，编译器会发现签名不再匹配。`flip` 则是每个三角形划分器自己保存的方向。

接下来这几行就是实验中三个按钮的对应关系。为方便观察，我把几次用户操作按顺序写在一起。

```cpp
QuadMesher quad;
TriMesher a{false}, b{true};

const Mesher* current = &quad;
print(viaVirtual(*current));  // [0 1 2 3]

current = &a;
print(viaVirtual(*current));  // [0 1 2][0 2 3]

current = &b;
print(viaVirtual(*current));  // [0 1 3][1 2 3]
```

`current` 的类型从头到尾都是 `const Mesher*`。编译器根据这个类型检查能否调用 `generate`。执行虚调用时，才根据所指对象的实际类型确定用哪份实现。常见的实现会借助虚函数表，理解这里的行为只需要分清**指针的类型**和**指针所指对象的类型**。

三个对象都在局部作用域里，程序没有用 `new`。虚函数可以和栈上的对象一起使用。若把任务交给后台，另一个问题就出现了，等它真正开始执行时，这个对象还活着吗？

## 不用虚函数，还能在运行时选择吗？

可以。先把两条划分规则写成普通的类。为了让它们像函数一样使用，我重载了调用运算符 `operator()`。

```cpp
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
```

现在 `Split rule{true};` 创建了一个记住对角线方向的对象。写下 `rule()`，就会调用它的 `operator()`。

如果只想给两条规则取名字，可以用**函数重载**。

```cpp
std::string_view name(const Quad&)  { return "quad"; }
std::string_view name(const Split&) { return "split"; }
```

这里编译器根据实参的静态类型选择函数。`name(Split{true})` 和 `name(Split{false})` 都会选中第二个重载。参数值变了，类型没变。

如果要让两种类型共用一段操作，就可以写**函数模板**。

```cpp
template<class T>
concept Generator = requires(const T& g) {
    { g() } -> std::same_as<Mesh>;
};

template<Generator G>
Mesh run(const G& g) {
    return g();
}
```

`Generator` 是一个用 C++20 `concept` 定义的约束。它要求能在常量对象上调用 `g()`，并且返回类型恰好为 `Mesh`。把 `run(42)` 写进程序，编译器会在检查这个要求时拒绝它。即使一个算法永远返回空网格，它仍可能通过这个检查。单元连接得对不对，还需要用数据验证。

回到最初的问题。`choice` 直到用户按键才有值，下面这段代码照样工作。

```cpp
if (choice == 0) return run(Quad{});
return run(Split{choice == 2});
```

编译器可以提前准备好 `run<Quad>` 和 `run<Split>`。用户运行程序时，`if` 再选择走哪条路径。**调用哪个模板实例可以在运行时决定，每个实例里的类型在编译时已经确定。**

有时我们希望把公共操作写成成员函数。比如给不同的划分规则增加一个 `count()`，统计生成了几个单元。下面用 CRTP（奇异递归模板模式）把这个成员函数放在基类中。

```cpp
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
```

派生类把自己的类型传给基类，基类因此能找到具体类的 `operator()`。这里的向下转换依赖一个前提，当前基类子对象确实属于对应的派生对象。单为统计单元数，我会直接写 `run(rule).size()`。只有多种类型都值得复用一组成员操作时，CRTP 带来的额外阅读成本才划算。

## 如果现在选择，十分钟后才执行

设想用户选了对角线 0–2，把任务放进队列，随后又在界面上选了 1–3。十分钟后，第一份任务应该画哪一条线？

我希望它仍然画 0–2。这个要求决定了任务要保存什么。

**只保存函数地址。** 一个普通函数指针可以记住调用哪个函数。

```cpp
Mesh cut(bool flip) { return Split{flip}(); }

Mesh (*fn)(bool) = &cut;
auto cells = fn(false);
```

`fn` 指向 `cut`。至于 `false`，得由调用者另外保存。如果执行时再去读界面，第一份任务就可能用了第二次的设置。

**把动作和参数作为一个整体保存。** 如果队列只关心“执行后给我一份网格”，可以用 `std::function`。

```cpp
bool flip = false;
std::function<Mesh()> job = Split{flip};

flip = true;
auto cells = job();  // 仍然连接 0 和 2
```

`job` 内部保存了一个 `Split` 对象，构造时已经把 `false` 复制进去了。它还可以改存 `Quad{}`。队列看到的始终是 `std::function<Mesh()>`。把具体可调用对象的类型藏在统一接口后面，这种做法叫**类型擦除**。

试着只改一行。

```cpp
std::function<Mesh()> job = [&flip] {
    return Split{flip}();
};
```

这次等 `flip` 被改成 `true` 再执行，画出来的就是 1–3。若变量已经销毁，再通过这个引用读取它还会引发未定义行为。`std::function` 负责保存可调用对象，引用捕获的对象依然需要自己管理生命周期。

**保留任务的具体种类。** 如果队列还要显示每一项用了什么规则，允许用户检查和编辑参数，我会考虑 `std::variant`。

```cpp
using Choice = std::variant<Quad, Split>;

Mesh viaVariant(const Choice& choice) {
    return std::visit([](const auto& rule) {
        return run(rule);
    }, choice);
}
```

`Choice` 可以按值保存一个 `Quad` 或一个 `Split`。执行时，`std::visit` 根据当前保存的类型调用对应的代码。进入 `run` 后，编译器又知道了具体类型。

这里同时用到了动态选择和静态多态。代价是候选类型要提前列出来。将来增加一种划分规则，需要更新这个列表，并检查已有访问操作是否都能处理它。

## 再加第四个选项

现在把需求改成“自动选择较短的对角线”。正方形的两条对角线一样长，所以还得换一个不规则四边形，约定等长时如何选择。

这个时候，我会先问，谁来比较长度？

如果调用者已经拿到了节点坐标，比较完长度就能得到一个 `bool`，那么 `Split` 原封不动就能用。菜单多了一项，派生类数量可以保持不变。

如果要把任务存起来，等几何修改后再根据**执行时的形状**自动选较短的对角线，提前保存一个 `bool` 就丢掉了用户的意图。此时需要保存“自动选择”这条规则，并约定执行时从哪里取得几何。

这也是我现在选择多态技术的顺序。

1. 变化的只是一个值吗？先试普通成员变量。
2. 不同类型要共享一段代码吗？先试重载或模板，需要明示约束时加上概念。
3. 想把多个相关操作交给同一个可替换对象吗？考虑虚函数。
4. 只需保存一次调用吗？看是否需要随函数一起保存状态，再选函数指针或 `std::function`。
5. 需要按值保留一组已知类型，还要检查它的具体种类吗？考虑 `std::variant`。

最后还有一个比语法更有用的问题。**从用户做出选择，到程序真正执行，中间允许什么发生变化，又有什么必须保持原样？**

## 在自己的电脑上试一次

保存上面的单文件示例。使用支持 C++20 的编译器，程序启动时会先检查各条路径生成的连接表。

在 Visual Studio 开发者命令提示符中运行：

```sh
cl /std:c++20 /EHsc mesh-polymorphism.cpp
mesh-polymorphism.exe
```

使用 GCC 或 Clang 时也可以这样编译：

```sh
c++ -std=c++20 mesh-polymorphism.cpp -o mesh
./mesh
```

依次输入 `g a g b g q g x`。`q`、`a`、`b` 负责切换对象，`g` 生成，`x` 退出。你应该得到下面四行连接表。

```text
[0 1 2 3]
[0 1 2][0 2 3]
[0 1 3][1 2 3]
[0 1 2 3]
```

再输入 `a b g x`。如果你能在按回车前预测这次只输出哪一行，就已经分清了选择对象和调用函数这两件事。
