---
title: 让编译器分清两种 ID
topic: C++
art: type
description: 同样是一个整数，怎样让刚体编号和运动副编号无法互换？
order: 3
date: "2026-12-26"
---
假设模型里刚体 7 和运动副 7 同时存在。删除运动副的函数收到刚体编号时，查表能找到记录，范围检查也会通过。错误发生得更早，在调用者把编号交出去的那一刻。

## 给整数取两个名字

```cpp
using BodyId = unsigned;
using JointId = unsigned;

void removeJoint(JointId);
BodyId body = 7;
// 在函数体内调用 removeJoint(body) 可以通过类型检查。
```

两个别名指向同一种类型。我们需要的是让编译器在对照形参时看见差异，同时保留一份存储和比较逻辑。

## 只把差异留在类型里

下面是一个可以用 C++17 编译的完整例子。

```cpp
#include <type_traits>

template <class Tag>
struct Id {
    explicit constexpr Id(unsigned v) : value(v) {}
    unsigned value;
};

struct BodyTag;
struct JointTag;
using BodyId = Id<BodyTag>;
using JointId = Id<JointTag>;

void removeJoint(JointId) {}

int main() {
    BodyId body{7};
    JointId joint{7};
    removeJoint(joint);
    // removeJoint(body); // 取消注释，观察编译错误
    static_assert(!std::is_same_v<BodyId, JointId>);
    static_assert(!std::is_convertible_v<BodyId, JointId>);
}
```

注意 Tag 没有出现在任何成员变量中。编译器确定模板特化的类型时，已经用到了模板实参。这里也没有创建 BodyTag 对象，只有声明就够了。

## 保证到哪里为止

试着把调用改成 `removeJoint(JointId{body.value})`。这一次可以编译，因为调用者主动取出了整数，再明确构造新的类型。

同样，文件中的数字 7 自己不会告诉程序属于哪张表。读文件时仍需要检查字段含义和对象是否存在。强类型能保护的区间，是从正确构造对象开始，到主动拆掉类型信息为止。
