<template>
<div>
  <div style="box-shadow: 0 0 10px rgba(0,0,0,.1); padding: 10px 20px; border-radius: 5px; margin-bottom: 10px">
    <span style="color: black;font-family: Arial,Sans-serif;font-size: 24px;display: block;text-align: center">农田环境信息</span>
  </div>

  <el-row :gutter="10">
    <el-col :span="12">
      <el-card>
        <div style="width: 100%; height: 400px" id="temp"></div>
      </el-card>
    </el-col>
    <el-col :span="12">
      <el-card>
        <div style="width: 100%; height: 400px" id="tu"></div>
      </el-card>
    </el-col>
  </el-row>

  <el-table :data="tableData" stripe :header-cell-style="{ backgroundColor: 'aliceblue', color: '#666' }" >
    <el-table-column prop="id" label="序号"  align="center"></el-table-column>
    <el-table-column prop="temp" label="温度数据"></el-table-column>
    <el-table-column prop="hum" label="湿度数据"></el-table-column>
    <el-table-column prop="tu" label="土壤湿度数据"></el-table-column>
    <el-table-column prop="time" label="时间" show-overflow-tooltip></el-table-column>
  </el-table>
  <div STYLE="margin: 10px 0">
    <el-pagination
        @current-change="handleCurrentChange"
        :current-page="pageNum"
        :page-size="pageSize"
        layout="total, prev, pager, next"
        :total="total">
    </el-pagination>
  </div>
</div>
</template>

<script>
import * as echarts from 'echarts';
const option1 = {
  title: {
    text: '温湿度数据'
  },
  tooltip: {
    trigger: 'axis'
  },
  xAxis: {
    type: 'category',
    data:['temp', 'hum']
  },
  yAxis: {
    type: 'value'
  },
  series: [
    {
      name: 'temp',
      type: 'line',
      stack: 'Total',

      data: []
    },
    {
      name: 'hum',
      type: 'line',
      stack: 'Total',

      data: []
    },
  ]
}
const option2 = {
  title: {
    text: '土壤湿度数据'
  },
  tooltip: {
    trigger: 'axis'
  },
  xAxis: {
    type: 'category',
    data: []
  },
  yAxis: {
    type: 'value'
  },
  series: [
    {
      data: [],
      type: 'line',
      smooth: true
    }
  ]
}
export default {
  name: "Data",
  data(){
    return {
      tableData: [],
      pageNum: 1,
      pageSize: 10,
      total: 0,
      clearTime: null
    }
  },
  created() {

  },

  mounted() {

    this.$nextTick(()=>{
      setInterval(() => {
        this.initChart()
      }, 2000);
    })

  },

  methods: {
    drawData () {
      this.$nextTick(()=>{
      let linetemp = document.getElementById('temp');
        let linehum = document.getElementById('hum');
      let lineChart = echarts.init(linetemp,linehum);
        lineChart.setOption(option1)
      })
      this.$nextTick(()=>{
      let linetu = document.getElementById('tu');
      let lineChart = echarts.init(linetu);
        lineChart.setOption(option2)
      })

      this.$request.get('/charts').then(res => {
        // 折线
        option1.series[0].data = []
        option1.xAxis.data = res.data.line1.time
        // console.log(option1.xAxis.data);
        option1.series[0].data = res.data.line1.temp
        option1.series[1].data = res.data.line2.hum
        this.$nextTick(()=>{
        lineChart.setOption(option1)
        })
        // 柱状图
        option2.series[0].data = []
        option2.xAxis.data = res.data.line3.time
        option2.series[0].data = res.data.line3.tu
        this.$nextTick(()=>{
        lineChart.setOption(option2)
        })
      })
    },

    load(pageNum){
      if(pageNum){
        this.pageNum=pageNum
      }
      this.$request.get('/farm/selectByPage',{
        params: {
          pageNum: this.pageNum,
          pageSize: this.pageSize,
        }
      }).then(res =>{
        this.tableData =res.data.records
        this.total=res.data.total
      })
    },
    handleCurrentChange(pageNum){
      this.load(pageNum)
    },
    // 初始化图表
    initChart () {
      // 基于准备好的dom，初始化echarts实例
      this.drawData()
      this.load()
    },

  }

}
</script>

<style scoped>

</style>