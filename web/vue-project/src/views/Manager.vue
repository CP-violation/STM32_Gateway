<template>
  <div>
    <el-container>
      <!--    侧边栏  -->
      <el-aside :width="asideWidth" style="min-height: 100vh; background-color: #124701">
        <div style="height: 60px; color: white; display: flex; align-items: center; justify-content: center">
          <img src="@/assets/logo1.png" alt="" style="width: 40px; height: 40px">
          <span style="margin-left: 20px" class="logo-title" v-show="!isCollapse">智慧农业</span>
        </div>

        <el-menu :collapse="isCollapse" :collapse-transition="false" router background-color="#124701"
                 text-color="rgba(255, 255, 255, 0.65)" active-text-color="#fff" style="border: none"
                 :default-active="$route.path">
          <el-menu-item index="/home">
            <i class="el-icon-s-home"></i>
            <span slot="title">系统首页</span>
          </el-menu-item>
          <el-submenu index="2">
            <template slot="title">
              <i class="el-icon-house"></i>
              <span>监测数据</span>
            </template>
            <el-menu-item index="/data">农田监测数据</el-menu-item>
            <el-menu-item index="/green">温室大棚监测数据</el-menu-item>
          </el-submenu>
         </el-menu>
      </el-aside>

      <el-container>
        <!--        头部区域-->
        <el-header>
          <i :class="collapseIcon" style="font-size: 26px" @click="handleCollapse"></i>
          <el-breadcrumb separator-class="el-icon-arrow-right" style="margin-left: 20px">
            <el-breadcrumb-item :to="{ path: '/' }">首页</el-breadcrumb-item>
          </el-breadcrumb>

          <div style="flex: 1; width: 0; display: flex; align-items: center; justify-content: flex-end">
            <i class="el-icon-quanping" style="font-size: 26px" @click="handleFull"></i>
            <el-dropdown placement="bottom">
            </el-dropdown>
          </div>

        </el-header>

        <!--        主体区域-->
        <el-main>
          <router-view />
        </el-main>

      </el-container>


    </el-container>
  </div>
</template>

<script>

// 首先通过 npm 安装 axios 命令： npm i axios -S  ，然后导入这个包，最后再mounted中使用
// import axios from 'axios'


// request 封装了 axios 并做了一些简化 ,详情可以自己去观看，因为每个vue可能都会用到 request，那就放到main.js 中进行全局绑定
// import request from '@/utils/request'

import axios from "axios";
import jsCookie from 'js-cookie';
export default {
  name: 'HomeView',
  data() {
    return {
      isCollapse: false,  // 不收缩
      asideWidth: '200px',
      collapseIcon: 'el-icon-s-fold',
    }
  },
  computed:{

  },
  // 当页面加载好触发
  mounted() {

  },
  methods: {

    handleFull() {
      document.documentElement.requestFullscreen()
    },
    handleCollapse() {
      this.isCollapse = !this.isCollapse
      this.asideWidth = this.isCollapse ? '64px' : '200px'
      this.collapseIcon = this.isCollapse ? 'el-icon-s-unfold' : 'el-icon-s-fold'
    },

  }
}
</script>

<style>
.full-screen-background {
  position: fixed; /* 定位为固定位置 */
  top: 0; /* 顶部对齐 */
  left: 0; /* 左边对齐 */
  width: 100%; /* 宽度为100% */
  height: 100%; /* 高度为100% */
  opacity: 0.7; /* 设置元素及其内容的透明度为50% */
  background: url('~@/assets/home.png') no-repeat center center; /* 背景图片 */
  background-size: cover; /* 背景图片覆盖整个元素 */
  z-index: -1; /* 将背景图层置于其他内容之下 */
}

.el-menu--inline {
  background-color: #124701 !important;
}

.el-menu--inline .el-menu-item {
  background-color: #124701 !important;
  padding-left: 49px !important;
}

.el-menu-item:hover, .el-submenu__title:hover {
  color: #fff !important;
}

.el-submenu__title:hover i {
  color: #fff !important;
}

.el-menu-item:hover i {
  color: #fff !important;
}

.el-menu-item.is-active {
  background-color: #12bd0c !important;
  border-radius: 5px !important;
  width: calc(100% - 8px);
  margin-left: 4px;
}

.el-menu-item.is-active i, .el-menu-item.is-active .el-tooltip {
  margin-left: -4px;
}

.el-menu-item {
  height: 40px !important;
  line-height: 40px !important;
}

.el-submenu__title {
  height: 40px !important;
  line-height: 40px !important;
}

.el-submenu .el-menu-item {
  min-width: 0 !important;
}

.el-menu--inline .el-menu-item.is-active {
  padding-left: 45px !important;
}


.logo-title {
  margin-left: 5px;
  font-size: 20px;
  transition: all .3s; /* 0.3s */
}

.el-header {
  box-shadow: 2px 0 6px rgba(1, 80, 27, 0.35);
  display: flex;
  align-items: center;
}
</style>