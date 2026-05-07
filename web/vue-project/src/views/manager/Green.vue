<template>
  <div>
    <div style="box-shadow: 0 0 10px rgba(0,0,0,.1); padding: 10px 20px; border-radius: 5px; margin-bottom: 10px">
      <span style="color: black;font-family: Arial,Sans-serif;font-size: 24px;display: block;text-align: center">温室大棚环境信息</span>
    </div>

    <el-row :gutter="10">
      <el-col :span="12">
        <el-card>
          <div style="width: 100%; height: 400px" id="co2"></div>
        </el-card>
      </el-col>
      <el-col :span="12">
        <el-card>
          <div style="width: 100%; height: 400px" id="light"></div>
        </el-card>
      </el-col>
    </el-row>

    <el-table :data="tableData" stripe :header-cell-style="{ backgroundColor: 'aliceblue', color: '#666' }" >
      <el-table-column prop="id" label="序号"  align="center"></el-table-column>
      <el-table-column prop="co2" label="CO2浓度数据"></el-table-column>
      <el-table-column prop="light" label="光照强度数据"></el-table-column>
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
    text: 'CO2浓度数据'
  },
  tooltip: {
    trigger: 'axis'
  },
  xAxis: {
    type: 'category',
    data:[]
  },
  yAxis: {
    type: 'value'
  },
  series: [
    {
      name: 'co2',
      type: 'line',
      stack: 'Total',

      data: []
    },
  ]
}
const option2 = {
  title: {
    text: '光照强度数据'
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
  name: "Green",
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
        let lineco2 = document.getElementById('co2');
        let lineChart = echarts.init(lineco2);
        lineChart.setOption(option1)
      })
      this.$nextTick(()=>{
        let linelight = document.getElementById('light');
        let lineChart = echarts.init(linelight);
        lineChart.setOption(option2)
      })

      this.$request.get('/charts2').then(res => {
        // 折线
        option1.series[0].data = []
        option1.xAxis.data = res.data.line1.time
        // console.log(option1.xAxis.data);
        option1.series[0].data = res.data.line1.co2
        this.$nextTick(()=>{
          lineChart.setOption(option1)
        })
        // 柱状图
        option2.series[0].data = []
        option2.xAxis.data = res.data.line2.time
        option2.series[0].data = res.data.line2.light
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