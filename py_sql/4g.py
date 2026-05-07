import socket
import mysql.connector
from datetime import datetime

# MySQL数据库连接配置
mysql_config = {
    'host': 'localhost',
    'user': 'root',
    'password': '137',
    'database': '4g',
    'charset': 'utf8'
}

# 连接MySQL数据库
conn = mysql.connector.connect(**mysql_config)
cursor = conn.cursor()

# 创建表格（如果不存在）
create_table_query = """
CREATE TABLE IF NOT EXISTS farm (
    id INT AUTO_INCREMENT PRIMARY KEY,
    temp INT,
    hum INT,
    tu INT,
    co2 INT,
    light INT,
    time TIMESTAMP DEFAULT CURRENT_TIMESTAMP
)
"""
cursor.execute(create_table_query)
conn.commit()

# 监听IP和端口
host = '192.168.0.124'
port = 1008

# 创建socket对象
server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server_socket.bind((host, port))
server_socket.listen(5)

print("Listening on {}:{}".format(host, port))

try:
    while True:
        client_socket, addr = server_socket.accept()
        print("Connection from:", addr)

        # 接收数据
        data = client_socket.recv(1024).decode('utf-8').strip()

        # 解析数据
        if data.startswith('#') and data.endswith('$'):
            data = data[1:-1]  # 去除开始符'#'和结束符'$'
            data_list = data.split(',')  # 用','分割数据
            if len(data_list) == 5:
                try:
                    temp = int(data_list[0])
                    hum = int(data_list[1])
                    tu = int(data_list[2])
                    co2 = int(data_list[3])
                    light = int(data_list[4])

                    # 获取当前时间
                    current_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S')

                    # 将数据插入到数据库
                    insert_query = """
                    INSERT INTO farm (temp, hum, tu, co2, light, time) VALUES (%s, %s, %s, %s, %s, %s)
                    """
                    cursor.execute(insert_query, (temp, hum, tu, co2, light, current_time))
                    conn.commit()

                    print("Data inserted into database.")
                except ValueError:
                    print("Invalid data format, skipping insertion.")
            else:
                print("Invalid data format, skipping insertion.")

        client_socket.close()

except KeyboardInterrupt:
    print("\nServer stopped.")

# 关闭数据库连接
cursor.close()
conn.close()