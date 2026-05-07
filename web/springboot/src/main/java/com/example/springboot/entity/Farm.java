package com.example.springboot.entity;


import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

@Data
@AllArgsConstructor
@NoArgsConstructor
@Builder
@TableName("farm")
public class Farm {
    @TableId(type = IdType.AUTO)
    private Integer id;
    private int temp;
    private int hum;
    private int tu;
    private int co2;
    private int light;
    private String time;

    @TableField(exist = false)
    private String token;

}

