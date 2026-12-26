<script setup>
import {computed,ref,watch,onMounted,onUnmounted,nextTick} from 'vue'
import {useData,useRoute} from 'vitepress'
import {Search,Sun,Moon,Github,ArrowUpRight,ArrowRight,Menu,X,ChevronLeft,SlidersHorizontal} from 'lucide-vue-next'
import {data as posts} from './posts.data.js'
import Art from './Art.vue'
const {frontmatter:f,isDark,page}=useData(),route=useRoute()
const links=[['首页','/','home'],['文章','/notes','notes'],['专题','/topics','topics'],['实验室','/lab','lab'],['关于','/about','about']]
const topics=[...new Set(posts.map(p=>p.topic))]
const filter=ref('全部'),menu=ref(false),dialog=ref(),input=ref(),query=ref('')
const shown=computed(()=>posts.filter(p=>filter.value==='全部'||p.topic===filter.value))
const results=computed(()=>posts.filter(p=>query.value.toLowerCase().trim().split(/\s+/).every(t=>p.search.includes(t))))
function find(){menu.value=false;query.value='';dialog.value.showModal();nextTick(()=>input.value.focus())}
function keys(e){if((e.metaKey||e.ctrlKey)&&e.key.toLowerCase()==='k'){e.preventDefault();find()}}
watch(()=>route.path,()=>{menu.value=false;dialog.value?.close();filter.value='全部'})
onMounted(()=>window.addEventListener('keydown',keys))
onUnmounted(()=>window.removeEventListener('keydown',keys))
</script>
<template>
<header><div class="wrap row">
<a class="brand" href="/"><img src="/mark.svg" alt="">LYF<span>Notes</span></a>
<nav :class="{open:menu}"><a v-for="[label,url,name] in links" :key="url" :href="url" :class="{active:(f.layout|| (f.topic?'notes':'about'))===name}" @click="menu=false">{{label}}</a></nav>
<div class="tools">
<button class="search" @click="find" aria-label="搜索文章"><Search/><span>搜索</span><kbd>Ctrl K</kbd></button>
<button @click="isDark=!isDark" aria-label="切换明暗主题"><Sun class="lightmode"/><Moon class="darkmode"/></button>
<a href="https://github.com/lyfawesome" aria-label="GitHub"><Github/></a>
<button class="burger" @click="menu=!menu" aria-label="菜单"><X v-if="menu"/><Menu v-else/></button>
</div></div></header>
<main class="wrap">
<section v-if="f.layout==='home'" class="hero">
<div class="intro">
<div class="tag"><span class="dot"/>交互实验 <i></i> 01 / 计算力学</div>
<h1>一根弹簧，<br>一个微分方程<span>。</span></h1>
<p>刚度翻倍，周期会减半吗？拖动滑块，观察位移曲线，再从牛顿第二定律推导答案。</p>
<a class="primary" href="/articles/spring">阅读文章 <ArrowRight/></a>
</div>
<Oscillator/>
</section>
<section v-if="['home','notes'].includes(f.layout)" class="feed">
<div v-if="f.layout==='home'" class="row section"><h2>最新文章</h2><a href="/notes">全部文章 <ArrowRight/></a></div>
<template v-else><h1>全部文章</h1><div class="filters"><button v-for="t in ['全部',...topics]" :key="t" :class="{selected:t===filter}" @click="filter=t">{{t}}</button></div></template>
<div class="cards"><a class="card" v-for="p in (f.layout==='home'?posts.slice(0,3):shown)" :key="p.url" :href="p.url">
<Art :kind="p.art"/><div class="info"><small>{{p.topic}} <i/> {{p.date}}</small><h3>{{p.title}}</h3><p>{{p.description}}</p></div></a></div>
</section>
<section v-else-if="f.layout==='topics'" class="narrow">
<h1>专题</h1><p>沿着问题阅读，也可以回到<a href="/notes">全部文章</a>。</p>
<div class="topic" v-for="t in topics" :key="t"><h2>{{t}}</h2><a v-for="p in posts.filter(p=>p.topic===t)" :key="p.url" :href="p.url">{{p.title}} <ArrowUpRight/></a></div>
</section>
<section v-else-if="f.layout==='lab'" class="narrow"><div class="tag"><SlidersHorizontal/>实验室 / 01</div><h1>弹簧的自由振动</h1>
<p>质量固定为 1 kg，忽略摩擦与阻尼。蓝点表示此刻的位移，右侧曲线预测未来 4 秒。调节刚度后，实验保持振幅和相位，重新计算周期。</p>
<Oscillator/><h2>试着让周期减半</h2><p>先复位，再把刚度从 16 调到 32 N/m。周期从 1.57 秒变成约 1.11 秒。把刚度继续调到 64 N/m，周期才会减半。</p><a href="/articles/spring">查看方程推导 →</a></section>
<section v-else-if="page.isNotFound" class="narrow"><h1>页面未找到</h1><a href="/notes">浏览文章 →</a></section>
<article v-else class="narrow">
<template v-if="f.topic"><a class="back" href="/notes"><ChevronLeft/> 全部文章</a><small>{{f.topic}} <i/> {{f.date}}</small><h1>{{f.title}}</h1></template>
<Content/>
<div v-if="f.topic" class="topic"><h2>延伸阅读</h2><a v-for="p in posts.filter(p=>p.title!==f.title)" :key="p.url" :href="p.url">{{p.title}} <ArrowUpRight/></a></div>
</article>
</main>
<footer class="wrap row"><span>© LYF Notes</span><a href="https://github.com/lyfawesome/lyfawesome.github.io">GitHub <ArrowUpRight/></a></footer>
<dialog ref="dialog" @click.self="dialog.close()" aria-label="搜索"><div><div class="row"><Search/><input ref="input" type="search" v-model="query" placeholder="搜索文章、公式或代码…" @keydown.enter="results.length && $event.target.closest('dialog').querySelector('a')?.click()"><button @click="dialog.close()" aria-label="关闭"><X/></button></div>
<a v-for="p in results" :key="p.url" :href="p.url" @click="dialog.close()">{{p.title}} <ArrowUpRight/></a><p v-if="!results.length">没有匹配的文章，换个关键词试试。</p></div></dialog>
</template>
