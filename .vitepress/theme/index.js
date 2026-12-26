import Layout from './Layout.vue'
import Oscillator from './Oscillator.vue'
import './style.css'
export default {Layout,enhanceApp({app}){app.component('Oscillator',Oscillator)}}
