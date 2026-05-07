import socket
from Crypto.Cipher import AES
import mysql.connector
import time
from Crypto.Util.Padding import pad, unpad

# AES加密解密设置
key = b'eadingcore140114'
iv = b'c15ee981a6cd8107'
cipher = AES.new(key, AES.MODE_CBC, iv)

# 创建数据库连接
mysql_conn = mysql.connector.connect(
    host="localhost",
    user="root",
    password="137",
    database="4g",
    charset='utf8'
)
mysql_cursor = mysql_conn.cursor()

# 创建socket对象
server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server_socket.bind(('192.168.0.124', 1008))
server_socket.listen(5)

# 循环监听端口并处理数据
while True:
    client_socket, address = server_socket.accept()
    print(f"Connection from {address} has been established!")

    # 接收加密数据
    encrypted_data = client_socket.recv(1024)
    print(encrypted_data)
    encrypted_data=pad(encrypted_data, AES.block_size)
    # 解密数据并解除填充
    decrypted_data = cipher.decrypt(encrypted_data)
    unpadded_data = unpad(decrypted_data, AES.block_size)
    # 解析解密后的数据
    decoded_data = unpadded_data.decode('utf-8').strip().split(',')

    # 插入数据库
    if len(decoded_data) == 5:
        temp, hum, tu, co2, light = map(int, decoded_data)
        print(temp, hum, tu, co2, light)
        current_time = time.strftime('%Y-%m-%d %H:%M:%S')
        insert_query = "INSERT INTO farm (temp, hum, tu, co2, light, time) VALUES (%s, %s, %s, %s, %s, %s)"
        mysql_cursor.execute(insert_query, (temp, hum, tu, co2, light, current_time))
        mysql_conn.commit()
        
    client_socket.close()

# 关闭数据库连接
mysql_cursor.close()
mysql_conn.close()
