import {defineConfig} from 'vitepress'
export default defineConfig({
 lang:'zh-CN',title:'LYF Notes',description:'从可以动手验证的问题出发，理解数学、力学与编程。',
 head:[['link',{rel:'icon',href:'/mark.svg'}]],markdown:{math:true},
 sitemap:{hostname:'https://lyfawesome.github.io'},
 appearance:true, lastUpdated:false
})
