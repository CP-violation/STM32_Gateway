package com.example.springboot.controller;

import cn.hutool.core.lang.Dict;
import com.example.springboot.common.Result;
import com.example.springboot.entity.Farm;
import com.example.springboot.service.FarmService;
import org.springframework.web.bind.annotation.*;

import javax.annotation.Resource;
import java.util.List;
import java.util.stream.Stream;

//提供接口返回数据
@RestController
public class WebController {

    @Resource
    FarmService farmService;
    @GetMapping("/")
    public Result hello(){
        return  Result.success("success");
    }

    @GetMapping("/charts")
    public Result charts() {
        // 包装折线图的数据
        List<Farm> allSensors = farmService.list(); // 首先获取所有传感器数据
        int size = allSensors.size();
// 确定子列表的开始索引
        int startIndex = Math.max(0, size - 20); // 如果列表长度小于20，则开始索引为0
// 获取最后20个数据（或更少的，如果列表长度小于20）
        List<Farm> list = allSensors.subList(startIndex, size);
        Stream<String> date1 = list.stream().map(Farm::getTime);
        Stream<Integer> temps = list.stream().map(Farm::getTemp);
        Stream<String> date2 = list.stream().map(Farm::getTime);
        Stream<Integer> hums = list.stream().map(Farm::getHum);
        Stream<String> date3 = list.stream().map(Farm::getTime);
        Stream<Integer> tus = list.stream().map(Farm::getTu);
        Dict lineList1 = Dict.create().set("time", date1).set("temp", temps);
        Dict lineList2 = Dict.create().set("time", date2).set("hum", hums);
        Dict lineList3 = Dict.create().set("time", date3).set("tu", tus);
        // 包装所有数据
        Dict res = Dict.create().set("line1", lineList1).set("line2", lineList2).set("line3", lineList3);
        return Result.success(res);
    }
    @GetMapping("/charts2")
    public Result charts2() {
        // 包装折线图的数据
        List<Farm> allFarms = farmService.list();
        int size = allFarms.size();
// 确定子列表的开始索引
        int startIndex = Math.max(0, size - 20); // 如果列表长度小于20，则开始索引为0
// 获取最后20个数据（或更少的，如果列表长度小于20）
        List<Farm> list = allFarms.subList(startIndex, size);
        Stream<String> date1 = list.stream().map(Farm::getTime);
        Stream<Integer> co2s = list.stream().map(Farm::getCo2);
        Stream<String> date2 = list.stream().map(Farm::getTime);
        Stream<Integer> lights = list.stream().map(Farm::getLight);
        Dict lineList1 = Dict.create().set("time", date1).set("co2", co2s);
        Dict lineList2 = Dict.create().set("time", date2).set("light", lights);
        // 包装所有数据
        Dict res = Dict.create().set("line1", lineList1).set("line2", lineList2);
        return Result.success(res);
    }
}
