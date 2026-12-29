import socket
import sys

BUFFER_SIZE = 1024


def main():
    server_ip = input("Enter Server IP address: ").strip()
    try:
        port = int(input("Enter Server Port number: "))
    except ValueError:
        print("Invalid port number.")
        sys.exit(1)

    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    except OSError as e:
        print(f"Socket creation failed: {e}")
        sys.exit(1)

    try:
        sock.connect((server_ip, port))
    except OSError as e:
        print(f"Connection failed: {e}")
        sys.exit(1)

    print(f"[+] Connected to server {server_ip}:{port}")

    try:
        while True:
            try:
                msg = input("\nEnter message (or type 'exit' to quit): ")
            except EOFError:
                break

            msg = msg.rstrip("\r\n")
            if msg == "exit":
                break
            if len(msg) == 0:
                continue

            sock.sendall((msg + "\n").encode("utf-8"))

            data = sock.recv(BUFFER_SIZE)
            if not data:
                print("[-] Server closed connection.")
                break

            reply = data.decode("utf-8", errors="replace").rstrip("\r\n")
            print(f"Server reply: {reply}")
    finally:
        sock.close()
        print("[*] Connection terminated.")


if __name__ == "__main__":
    main()