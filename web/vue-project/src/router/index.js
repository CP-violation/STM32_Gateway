import Vue from 'vue'
import VueRouter from 'vue-router'

Vue.use(VueRouter)
const originalPush = VueRouter.prototype.push
VueRouter.prototype.push = function push(location) {
    return originalPush.call(this, location).catch(err => err)
}
const routes = [
    {
        path: '/',
        name: 'Manager',
        component: () => import('../views/Manager.vue'),
        redirect: '/home',
        children:[
            {path: 'home',name: 'Home',component: ()=> import('../views/manager/Home')},
            {path: 'data',name: 'Data',component: ()=> import('../views/manager/Data')},
            {path: 'green',name: 'Green',component: ()=> import('../views/manager/Green')}
        ]
    }
]

const router = new VueRouter({
    mode: 'history',
    base: process.env.BASE_URL,
    routes
})

export default router
