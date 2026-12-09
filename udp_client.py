
import socket

HOST = "127.0.0.1"
PORT = 5005

# Create UDP socket
client_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# Request filename
filename = input("Enter filename to request: ")

# Send filename to server
client_socket.sendto(filename.encode(), (HOST, PORT))

# Receive file content
data, _ = client_socket.recvfrom(4096)

print("\n--- File Content ---\n")
print(data.decode())

client_socket.close()
