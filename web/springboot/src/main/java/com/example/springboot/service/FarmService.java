package com.example.springboot.service;

import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.example.springboot.entity.Farm;
import com.example.springboot.mapper.FarmMapper;
import org.springframework.stereotype.Service;

@Service
public class FarmService extends ServiceImpl<FarmMapper, Farm> {

}
