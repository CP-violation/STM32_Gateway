import socket
import mysql.connector
from Crypto.Cipher import AES
# 对应的模块
from Crypto.Util.Padding import pad
# AES key and IV
AES_IV = b"c15ee981a6cd8107"
AES_key = b"eadingcore140114"

# Decrypt function
def aes_decrypt(data):
    aes = AES.new(AES_key, AES.MODE_CBC, AES_IV)
    data = pad(data, 16)
    decrypted_data = aes.decrypt(data)
    return bytes.decode(decrypted_data)

# Connect to MySQL database
db_connection = mysql.connector.connect(
    host="localhost",
    user="root",
    password="137",
    database="4g",
    charset='utf8'
)

# Function to insert data into MySQL database
def insert_data(temp, hum, tu, co2, light):
    cursor = db_connection.cursor()
    query = "INSERT INTO farm (temp, hum, tu, co2, light) VALUES (%s, %s, %s, %s, %s)"
    values = (temp, hum, tu, co2, light)
    cursor.execute(query, values)
    db_connection.commit()
    cursor.close()

# Listen on the specified IP and port
ip = "192.168.0.124"
port = 1008

server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server_socket.bind((ip, port))
server_socket.listen(5)

while True:
    client_socket, addr = server_socket.accept()
    data = client_socket.recv(1024)
    print(data)
    if data:
        decrypted_data = aes_decrypt(data)
        temp, hum, tu, co2, light = map(int, decrypted_data.split(','))
        print(temp, hum, tu, co2, light)
        # Insert data into MySQL database
        insert_data(temp, hum, tu, co2, light)

        # Print decrypted data with formatting
        print("#{}$".format(decrypted_data))