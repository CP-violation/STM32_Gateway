// 全局生效文件
import Vue from 'vue'
import App from './App.vue'
import router from './router'

// 引入Element-ui
import ElementUI from 'element-ui';
import 'element-ui/lib/theme-chalk/index.css';

import '@/assets/css/global.css'  // 这个@ 指的是src目录
import '@/assets/css/iconfont/iconfont.css'


// request 封装了 axios 并做了一些简化 ,详情可以自己去观看
import request from '@/utils/request'

Vue.config.productionTip = false
Vue.use(ElementUI, {size: 'small'});

// 全局绑定 request
Vue.prototype.$request = request

new Vue({
    router,
    render: h => h(App)
}).$mount('#app')  // new 一个vue对象挂载到id为app的div对象，之后所有的vue所有的内容都会在div中进行渲染展示
