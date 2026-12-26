<script setup>
import {ref,computed,onMounted,onUnmounted} from 'vue'
import {Play,Pause,RotateCcw} from 'lucide-vue-next'
const k=ref(16),phase=ref(.6),run=ref(false)
const w=computed(()=>Math.sqrt(k.value)), offset=computed(()=>57*Math.cos(phase.value))
let id,last
function frame(now){
 if(last)phase.value=(phase.value+Math.min(.05,(now-last)/1000)*w.value)%(2*Math.PI)
 last=now
 id=requestAnimationFrame(frame)
}
function toggle(){
 run.value=!run.value;last=0
 if(run.value)id=requestAnimationFrame(frame);else cancelAnimationFrame(id)
}
function reset(){if(run.value)toggle();phase.value=0;k.value=16}
onMounted(()=>{if(!matchMedia('(prefers-reduced-motion: reduce)').matches)toggle()})
onUnmounted(()=>cancelAnimationFrame(id))
const spring=computed(()=>{
 const step=(211+offset.value)/10
 return Array.from({length:401},(_,i)=>{
  const a=i*Math.PI/20
  return 'L'+(94+i*step/40+12*(Math.cos(a)-1)).toFixed(1)+' '+(106+31*Math.sin(a)-0).toFixed(1)
 }).join(' ')
})
const wave=computed(()=>Array.from({length:361},(_,i)=>[68+i*1.34,255-41*Math.cos(phase.value+w.value*i/90)].join(',')).join(' '))
</script>
<template>
<div class="osc">
<svg viewBox="0 0 600 330" role="img" aria-label="质量为一千克的物块在光滑水平面上做简谐运动。下图从左到右显示当前及按当前刚度预测的未来四秒的位移。">
<defs>
<pattern id="hatch" width="7" height="7" patternUnits="userSpaceOnUse"><path d="M0 7 7 0" stroke="currentColor" opacity=".6"/></pattern>
<linearGradient id="metal" x2="0" y2="1"><stop stop-color="#588bff"/><stop offset="1" stop-color="#2352eb"/></linearGradient>
</defs>
<g fill="none" stroke="currentColor" stroke-width="1.5">
<path d="M54 51h14v97H54zM54 148h496v10H54z" fill="url(#hatch)" stroke="none"/>
<path d="M68 51v97h482" stroke-width="2"/>
<path d="M385 18v149" stroke-dasharray="5 5" opacity=".5"/>
<path :d="'M68 106h26 '+spring+' h30'" stroke="var(--blue)" stroke-width="3" stroke-linecap="round"/>
<path :d="'M385 36h'+offset" stroke="var(--blue)" stroke-width="2"/>
<path :d="'M'+(385+offset)+' 36l'+(offset>0?-7:7)+' -4v8Z'" stroke="none" fill="var(--blue)"/>
<g :transform="'translate('+offset+' 0)'">
<path d="M335 64h100l14 -10H349Z" fill="#a4c6ff" stroke="#1e49c5"/>
<path d="M435 64l14 -10v82l-14 12Z" fill="#163eaf" stroke="#1e49c5"/>
<rect x="335" y="64" width="100" height="84" rx="2" fill="url(#metal)" stroke="#1e49c5"/>
<text x="385" y="114" stroke="none" fill="white" text-anchor="middle" font-size="26" font-family="Georgia" font-style="italic">m</text>
</g>
<path d="M68 201v108M68 255h498m-7 -4 7 4 -7 4" opacity=".6"/>
<path d="M68 214h482M68 296h482M189 207v94M309 207v94M430 207v94M550 207v94" opacity=".23" stroke-dasharray="4 5"/>
<polyline :points="wave" stroke="var(--blue)" stroke-width="2.7"/>
<circle cx="68" :cy="255-offset*41/57" r="6" fill="var(--blue)" stroke="var(--surface)" stroke-width="2"/>
</g>
<g font-family="Georgia" font-size="20" font-style="italic" fill="currentColor"><text x="192" y="52">k</text><text x="458" y="40" fill="var(--blue)">x(t)</text><text x="28" y="217">x</text><text x="570" y="261">Δt</text></g>
<g font-size="13" font-family="monospace" fill="currentColor" opacity=".78"><text x="56" y="322">0 s</text><text x="535" y="322">4 s</text></g>
</svg>
<div class="controls">
<button :aria-label="run?'暂停':'播放'" @click="toggle"><Pause v-if="run" fill="currentColor"/><Play v-else fill="currentColor"/></button>
<button aria-label="复位" title="复位" @click="reset"><RotateCcw/></button>
<label>刚度 k <input aria-label="刚度" type="range" min="4" max="64" v-model.number="k"/><b>{{k}} N/m</b></label>
<span>周期 <b>{{(2*Math.PI/w).toFixed(2)}} s</b></span>
</div></div>
</template>
