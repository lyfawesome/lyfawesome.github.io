<script setup>
defineProps({kind:String})
</script>
<template>
<svg viewBox="0 0 360 155" class="art" :class="kind" aria-hidden="true">
<g fill="none" stroke="currentColor" stroke-width="1.45" stroke-linejoin="round">
<g v-if="kind==='matrix'">
<g opacity=".23" transform="matrix(1 -.23 .56 1 -44 42)">
<path v-for="i in 23" :key="i" :d="'M'+i*19+' -90v310'"/>
<path v-for="i in 14" :key="'t'+i" :d="'M-50 '+(i*19-60)+'h520'"/>
</g>
<path d="M32 132 334 63M196 152 116 7" stroke-width="1.6"/>
<path d="M166 101 127 31 229 8 268 78Z" fill="currentColor" fill-opacity=".14"/>
<path d="M166 101 127 31M166 101 268 78" stroke-width="3"/>
<path d="M127 31l1 13 9-5zM268 78l-13-3 2 11z" fill="currentColor"/>
<circle cx="166" cy="101" r="4" fill="currentColor"/>
<text x="108" y="31">v</text><text x="270" y="71">u</text>
</g>
<g v-else-if="kind==='type'">
<g stroke-dasharray="4 4" opacity=".55"><path d="M180 0v155M80 60l197 93M280 60 83 153M59 102l194-92M305 103 110 10"/></g>
<g v-for="(d,i) in [[-51,22],[51,22],[0,-20]]" :key="i" :transform="'translate('+d[0]+' '+d[1]+')'">
<path d="M180 30 225 52 180 74 135 52Z" fill="var(--wash)"/>
<path d="M135 52 180 74V120L135 98Z" fill="var(--wash)"/>
<path d="M225 52 180 74V120L225 98Z" fill="var(--wash)"/>
<path d="M135 52 180 74V120L135 98Z" fill="currentColor" opacity=".13"/>
<path d="M225 52 180 74V120L225 98Z" fill="currentColor" :opacity="i===2?.85:.34"/>
<path d="M180 30V76L135 98M180 76 225 98" opacity=".45" stroke-dasharray="3 3"/>
</g></g>
<g v-else-if="kind==='link'">
<g v-for="x in [83,267]" :key="x"><circle :cx="x" cy="112" :r="x===83?49:93" stroke-dasharray="3 4" opacity=".46"/><path :d="'M'+x+' 112l-13 15h26z'" fill="var(--wash)"/><path :d="'M'+(x-21)+' 127h42m-34 0-7 7m16-7-7 7m16-7-7 7m16-7-7 7m16-7-7 7'"/></g>
<path d="M83 112 111 72 220 32 267 112" stroke-width="18" stroke-linecap="round"/>
<path d="M83 112 111 72 220 32 267 112" stroke="var(--wash)" stroke-width="14" stroke-linecap="round"/>
<path d="M111 72 220 32" stroke-width="14" stroke-linecap="round" opacity=".68"/>
<circle v-for="[x,y] in [[83,112],[111,72],[220,32],[267,112]]" :key="x" :cx="x" :cy="y" r="5" fill="var(--wash)"/>
<path d="M33 112H325M83 112 163 0M267 112 202 1" opacity=".6" stroke-dasharray="9 4 2 4"/>
</g>
<g v-else><path v-for="i in 12" :key="i" :d="'M0 '+(80+i*3)+'q45 -94 90 -10t90 -10t90 -10t90 -10'" :opacity="i*.08"/></g>
</g></svg>
</template>
