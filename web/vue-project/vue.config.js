const {defineConfig} = require('@vue/cli-service')
module.exports = defineConfig({
    transpileDependencies: true,
    devServer: {
        port: 7070 // 全局修改vue工程的端口号
    },
    chainWebpack: config => {
        config.plugin('html')
            .tap(args => {
                args[0].title = "农业数据实时监测系统";
                return args;
            })
    }
})
