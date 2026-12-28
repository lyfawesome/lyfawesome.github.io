<script setup>
import { computed, ref } from 'vue'

const choices = [
  { label: '保留四边形', object: 'quad', type: 'QuadMesher', cells: '[0 1 2 3]' },
  { label: '连接 0 和 2', object: 'a', type: 'TriMesher', cells: '[0 1 2][0 2 3]' },
  { label: '连接 1 和 3', object: 'b', type: 'TriMesher', cells: '[0 1 3][1 2 3]' }
]
const selected = ref(0)
const last = ref(0)
const count = ref(1)
const result = computed(() => choices[last.value])
function generate() {
  last.value = selected.value
  count.value++
}
</script>

<template>
  <section class="mesh-demo" aria-label="正方形网格划分实验">
    <div class="mesh-choices" role="group" aria-label="选择当前对象">
      <button v-for="(choice, i) in choices" :key="choice.object" type="button"
        :aria-pressed="selected === i" @click="selected = i">{{ choice.label }}</button>
    </div>
    <div class="mesh-action">
      <code>current = &amp;{{ choices[selected].object }};</code>
      <button type="button" @click="generate">生成网格</button>
    </div>
    <div class="mesh-result">
      <svg viewBox="0 0 156 156" role="img" :aria-label="'上次生成的网格，' + result.label">
        <rect x="25" y="25" width="106" height="106" fill="currentColor" opacity=".08"/>
        <path v-if="last" :d="last === 1 ? 'M25 131H131V25Z' : 'M25 25V131H131Z'"
          fill="currentColor" opacity=".18"/>
        <g stroke="currentColor" stroke-width="2" fill="none">
          <rect x="25" y="25" width="106" height="106"/>
          <path v-if="last" :d="last === 1 ? 'M25 131L131 25' : 'M131 131L25 25'"/>
        </g>
        <g fill="currentColor">
          <circle cx="25" cy="131" r="4"/><circle cx="131" cy="131" r="4"/>
          <circle cx="131" cy="25" r="4"/><circle cx="25" cy="25" r="4"/>
        </g>
        <g font-size="15" text-anchor="middle" fill="var(--ink, currentColor)">
          <text x="13" y="146">0</text><text x="143" y="146">1</text>
          <text x="143" y="18">2</text><text x="13" y="18">3</text>
        </g>
      </svg>
      <div role="status" aria-live="polite" aria-atomic="true">
        <span>第 {{ count }} 次生成 · {{ result.label }}</span>
        <code>{{ result.type }}::generate()</code>
        <code v-if="last">flip = {{ last === 2 ? 'true' : 'false' }}</code>
        <strong>{{ result.cells }}</strong>
        <span v-if="selected !== last" class="pending">已切换对象，点击生成更新结果</span>
      </div>
    </div>
  </section>
</template>

<style scoped>
.mesh-demo{margin:1.6rem 0;padding:clamp(12px,3vw,22px);background:var(--surface);border:1px solid var(--border);border-radius:14px;font-size:15px;line-height:1.6}
.mesh-choices,.mesh-action,.mesh-result{display:flex;flex-wrap:wrap;gap:8px;align-items:center}
.mesh-demo button{padding:7px 12px;justify-content:center;border-radius:7px;font:inherit;cursor:pointer}
.mesh-choices button{flex:1 1 auto;background:var(--bg);color:inherit;border:1px solid var(--border)}
.mesh-choices [aria-pressed=true]{color:var(--blue);border-color:currentColor;background:var(--paper);box-shadow:inset 0 0 0 1px currentColor}
.mesh-demo button:focus-visible{outline:3px solid var(--blue);outline-offset:3px}
.mesh-action{justify-content:space-between;margin:16px 0}
.mesh-action button{background:#224dc8;color:#fff;border:0}
.mesh-action button:hover{background:#183896}
.mesh-result{border-top:1px solid var(--border);padding-top:12px;gap:clamp(10px,4vw,30px);justify-content:center}
.mesh-result svg{display:block;width:clamp(106px,26vw,158px);color:var(--blue)}
.mesh-result>div{min-width:0;flex:1 1 210px}
.mesh-demo code,.mesh-result strong{display:block;overflow-wrap:anywhere;background:none;padding:0;font:14px/1.8 Consolas,monospace}
.mesh-result strong{font-size:16px;font-weight:600;letter-spacing:.03em}
.mesh-result span{display:block;color:var(--muted);font-size:14px}
.mesh-result .pending{color:var(--blue);margin-top:5px}
</style>
