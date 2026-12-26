import {createContentLoader} from 'vitepress'
export default createContentLoader('articles/*.md',{
 includeSrc:true,transform(pages){return pages.map(({url,frontmatter:f,src})=>({
 ...f,url,search:src.replace(/<[^>]*>/g,' ').toLowerCase()
 })).sort((a,b)=>b.order-a.order)}
})
