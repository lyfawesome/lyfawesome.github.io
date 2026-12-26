# [LYF Notes](https://lyfawesome.github.io/)

数学、计算力学与软件工程的中文技术笔记。使用 VitePress 和 Vue，文章和插图都在这个仓库里，GitHub Actions 构建后发布到 GitHub Pages。

## 写一篇文章

在 articles 下创建英文短文件名的 Markdown 文件，例如 `articles/energy.md`。文件名会进入网址，发布后尽量保持稳定。复制以下开头，替换内容。

```yaml
---
title: 从能量理解振动
topic: 计算力学
art: spring
description: 用一个可计算的例子检查能量变化。
order: 5
date: "2026-12-26"
---
```

正文从引言开始，页面已有标题。用二级标题分节，公式使用 `$...$` 或独立成段的 `$$...$$`。order 越大越靠前，首页展示前三篇。art 可选 matrix、type、link、spring。专题和全文检索自动更新。文章和提交历史公开，只提交可公开的内容。

## 本地预览与发布

使用 Node.js 24，在仓库根目录运行：

```sh
npm ci
npm run dev
npm run build
npm run preview
```

向 main 推送后，在 [Actions](https://github.com/lyfawesome/lyfawesome.github.io/actions) 查看发布结果。只部署生成的静态文件。页面布局和实验组件位于 .vitepress/theme，首页推荐文章在 Layout.vue 中指定。
