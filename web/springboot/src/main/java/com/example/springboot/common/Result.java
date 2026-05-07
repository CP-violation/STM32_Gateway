package com.example.springboot.common;

import lombok.*;

@Getter
@Setter
@AllArgsConstructor
@NoArgsConstructor
@Builder
public class Result {

    public static final String CODE_SUCCESS = "200";

    // 没有权限
    public static final String CODE_AUTH_ERROR = "401";

    // 服务器内部异常，但是只知道是异常，无法确定异常到底是什么，这个时候就要用到msg,及错误详细信息
    public static final String CODE_SYS_ERROR = "500";

    // 状态码
    private String code;

    // 消息
    private String msg;

    // 数据 ，数据从data返回出去 返回user Object 就是user 返回List Object 就是List，object父类
    private Object data;


    public static Result success() {
        return new Result(CODE_SUCCESS, "请求成功", null);
    }

    public static Result success(Object data) {
        return new Result(CODE_SUCCESS, "请求成功", data);
    }

    public static Result error(String msg) {
        return new Result(CODE_SYS_ERROR, msg, null);
    }

    public static Result error(String code, String msg) {
        return new Result(code, msg, null);
    }

    public static Result error() {
        return new Result(CODE_SYS_ERROR, "系统错误", null);
    }


}
