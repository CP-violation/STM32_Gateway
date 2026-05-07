<template>
<div>
    <div class="full-screen-background">
      <!-- 这里放置其他内容 -->
    </div>
    <div style="box-shadow: 0 0 10px rgba(0,0,0,.1); padding: 10px 20px; border-radius: 5px; margin-bottom: 10px">
      <span style="color: black;font-family: Arial,Sans-serif;font-size: 24px;display: block;text-align: center">欢迎登录农业监测系统</span>
    </div>
    <div style="display: flex;">
      <el-card style="width: 30%;margin-right: 30px;margin-left: 40px;opacity: 0.8;">
        <div slot="header" class="clearfix">
                <span
                    style="color: black;font-family: Arial,Sans-serif;font-size: 20px;display: block;text-align: center">温度数据</span>
        </div>
        <el-row :gutter="20">
          <el-col :span="6"><div class="grid-content bg-purple">
            <img src="~@/assets/温度.png"style="width: 120px;text-align: center;" class="image">
          </div></el-col>
          <el-col :span="16"><div class="grid-content bg-purple">
            <div style="padding: 14px;text-align: center;">
              <div style="font-size: 20px;color: deepskyblue;margin-bottom: 5px;">温度</div>
              <div style="font-size: 20px;color: red;margin-bottom: 5px;">{{temp}}℃</div>
            </div>
          </div></el-col>
        </el-row>
      </el-card>

      <el-card style="width: 30%;margin-right: 30px;opacity: 0.8;">
        <div slot="header" class="clearfix">
                <span
                    style="color: black;font-family: Arial,Sans-serif;font-size: 20px;display: block;text-align: center">湿度数据</span>
        </div>
        <el-row :gutter="20">
          <el-col :span="6"><div class="grid-content bg-purple">
            <img src="~@/assets/湿度.png"style="width: 120px;text-align: center;" class="image">
          </div></el-col>
          <el-col :span="18"><div class="grid-content bg-purple">
            <div style="padding: 14px;text-align: center;">
              <div style="font-size: 20px;color: deepskyblue;margin-bottom: 5px;">湿度</div>
              <div style="font-size: 20px;color: red;margin-bottom: 5px;">{{hum}}%</div>
            </div>
          </div></el-col>
        </el-row>
      </el-card>
      <el-card style="width: 30%;margin-right: 40px;opacity: 0.8;">
        <div slot="header" class="clearfix">
                <span
                    style="color: black;font-family: Arial,Sans-serif;font-size: 20px;display: block;text-align: center">土壤湿度数据</span>
        </div>
        <el-row :gutter="20">
          <el-col :span="6"><div class="grid-content bg-purple">
            <img src="~@/assets/土壤湿度.png"style="width: 120px;text-align: center;" class="image">
          </div></el-col>
          <el-col :span="18"><div class="grid-content bg-purple">
            <div style="padding: 14px;text-align: center;">
              <div style="font-size: 20px;color: deepskyblue;margin-bottom: 5px;">土壤湿度</div>
              <div style="font-size: 20px;color: red;margin-bottom: 5px;">{{tu}}%</div>
            </div>
          </div></el-col>
        </el-row>
      </el-card>
    </div>
  <div style="display: flex;margin-top: 20px">
    <el-card style="width: 50%;margin-right: 30px;margin-left: 220px;opacity: 0.8;">
      <div slot="header" class="clearfix">
                <span
                    style="color: black;font-family: Arial,Sans-serif;font-size: 20px;display: block;text-align: center">CO2浓度数据</span>
      </div>
      <el-row :gutter="20">
        <el-col :span="6"><div class="grid-content bg-purple">
          <img src="~@/assets/co2.png"style="width: 120px;text-align: center;" class="image">
        </div></el-col>
        <el-col :span="16"><div class="grid-content bg-purple">
          <div style="padding: 14px;text-align: center;">
            <div style="font-size: 20px;color: deepskyblue;margin-bottom: 5px;">CO2浓度</div>
            <div style="font-size: 20px;color: red;margin-bottom: 5px;">{{co2}}PPM</div>
          </div>
        </div></el-col>
      </el-row>
    </el-card>

    <el-card style="width: 50%;margin-right: 220px;opacity: 0.8;">
      <div slot="header" class="clearfix">
                <span
                    style="color: black;font-family: Arial,Sans-serif;font-size: 20px;display: block;text-align: center">光照强度数据</span>
      </div>
      <el-row :gutter="20">
        <el-col :span="6"><div class="grid-content bg-purple">
          <img src="~@/assets/光照强度.png"style="width: 120px;text-align: center;" class="image">
        </div></el-col>
        <el-col :span="18"><div class="grid-content bg-purple">
          <div style="padding: 14px;text-align: center;">
            <div style="font-size: 20px;color: deepskyblue;margin-bottom: 5px;">光照强度</div>
            <div style="font-size: 20px;color: red;margin-bottom: 5px;">{{light}}LUX</div>
          </div>
        </div></el-col>
      </el-row>
    </el-card>
  </div>
</div>
</template>

<script>
import axios from "axios";
export default {
  name: "Home",
  data(){
    return{
      temp: "",
      hum: "",
      co2: "",
      tu: "",
      light: "",
      rules: {
        temp: [],
        hum: [],
        co2: [],
        tu: [],
        light: []
      },
      timer: null,
    }
  },
  computed: {},
  watch: {},
  created() {
    this.getData()
    this.timer = setInterval(() => {
      this.getData()
    }, 5000)

  },
  mounted() {},
  beforeDestroy() {
    if (this.timer) {
      clearInterval(this.timer); //关闭
      console.log("定时器销毁")
    } //利用vue的生命周期函数
  },
  methods: {
    getData() {
      this.$request.get('/farm/selectLast').then(res => {
        if (res.code === '200') {
          // this.$message.success(res.msg)
          this.temp = res.data.temp
          this.hum = res.data.hum
          this.tu = res.data.tu
          this.co2 = res.data.co2
          this.light =res.data.light
          if(this.temp>35||this.hum>90||this.co2>450||this.tu<50)
            this.open()
        } else {
          this.$message.error(res.msg);
        }

      })
    },
    open() {
      this.$message({
        showClose: true,
        message: '警告：监测数据异常',
        type: 'warning'
      });
    },
  }

}
</script>

<style scoped>

</style>