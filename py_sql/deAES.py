#coding: utf-8
from Crypto.Cipher import AES

from Crypto.Util.Padding import pad, unpad
from urllib import parse
import base64
import re
# AES加密解密设置
key = b'eadingcore140114'
iv = b'c15ee981a6cd8107'


 
# 循环监听端口并处理数据
while True:
    encrypted_data = b'8iBYMW7tqs7W0nON2ctXEA=='  
    # 解密数据并解除填充
    cipher = AES.new(key, AES.MODE_CBC, iv)
    decrypted_data = cipher.decrypt(base64.b64decode(encrypted_data))
    # decrypted_data=pad(decrypted_data,16)
    decrypted_data = unpad(decrypted_data,AES.block_size) 
    decrypted_data=decrypted_data.decode('utf8','ignore')
    print(decrypted_data)

    if decrypted_data.startswith('#') and decrypted_data.endswith('$'):
        decrypted_data = decrypted_data[1:-1]  #去除开始符'#'和结束符'$'
        decrypted_data = decrypted_data.strip().split(',')
        print(decrypted_data)
    if len(decrypted_data) == 5:
        temp, hum, tu, co2, light = map(int, decrypted_data)
        print(temp, hum, tu, co2, light)


