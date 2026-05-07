package com.example.springboot.controller;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.example.springboot.common.Result;
import com.example.springboot.entity.Farm;
import com.example.springboot.service.FarmService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.sql.SQLException;
import java.util.List;

@CrossOrigin
@RestController
@RequestMapping("/farm")
public class FarmController {
    @Autowired
    FarmService farmService;

    @PostMapping("/update")
    public Result update(@RequestBody Farm farm){
        farmService.updateById(farm);
        return Result.success();
    }
    @DeleteMapping("/delete/{id}")
    public Result delete(@PathVariable Integer id){
        farmService.removeById(id);
        return Result.success();
    }
    @DeleteMapping("/delete/batch")
    public Result batchDelete(@RequestBody List<Integer> ids){
        farmService.removeBatchByIds(ids);
        return Result.success();
    }
    @GetMapping("/selectAll")
    public Result selectAll(){
        List<Farm> List= farmService.list (new QueryWrapper<Farm>().orderByDesc("id"));
        return Result.success(List);
    }
    @GetMapping("/selectById/{id}")
    public Result selectById(@PathVariable Integer id){
        Farm farm= farmService.getById (id);
        return Result.success(farm);
    }
    @GetMapping("/selectByPage")
    public Result selectByPage(@RequestParam Integer pageNum,@RequestParam Integer pageSize){
        QueryWrapper<Farm> queryWrapper=new QueryWrapper<Farm>().orderByDesc("id");
        com.baomidou.mybatisplus.extension.plugins.pagination.Page<Farm> page=  farmService.page (new Page<>(pageNum,pageSize),queryWrapper);
        return Result.success(page);
    }
    @GetMapping("/selectLast")
    public Result selectLast(){
        QueryWrapper<Farm> queryWrapper = new QueryWrapper<Farm>().orderByDesc("id").last("LIMIT 1");
        Farm farm = farmService.getOne(queryWrapper);
        return Result.success(farm);
    }
}
