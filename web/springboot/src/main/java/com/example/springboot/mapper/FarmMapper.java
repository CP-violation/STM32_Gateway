package com.example.springboot.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.example.springboot.entity.Farm;
import org.apache.ibatis.annotations.Mapper;

@Mapper
public interface FarmMapper extends BaseMapper<Farm> {
}
