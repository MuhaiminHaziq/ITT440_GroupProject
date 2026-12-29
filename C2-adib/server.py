import socket
import sys
import threading

BUFFER_SIZE = 1024


def handle_client(conn: socket.socket, addr):
    client_ip, client_port = addr
    print(f"[+] Client connected from {client_ip}:{client_port}")

    try:
        while True:
            data = conn.recv(BUFFER_SIZE)
            if not data:
                print(f"[-] Client {client_ip}:{client_port} disconnected.")
                break

            message = data.decode("utf-8", errors="replace").rstrip("\r\n")
            if len(message) == 0:
                continue

            print(f'[{client_ip}:{client_port}] Received: "{message}"')
            reversed_text = message[::-1]
            print(f'[{client_ip}:{client_port}] Sending back: "{reversed_text}"')

            conn.sendall((reversed_text + "\n").encode("utf-8"))
    except ConnectionResetError:
        print(f"[-] Client {client_ip}:{client_port} disconnected abruptly.")
    finally:
        conn.close()


def main():
    try:
        port = int(input("Enter listening port number: "))
    except ValueError:
        print("Invalid port number.")
        sys.exit(1)

    try:
        server_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    except OSError as e:
        print(f"Socket failed: {e}")
        sys.exit(1)

    server_sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

    try:
        server_sock.bind(("0.0.0.0", port))
    except OSError as e:
        print(f"Bind failed: {e}")
        sys.exit(1)

    server_sock.listen(5)
    print(f"[*] Python Server listening on port {port}...")

    try:
        while True:
            try:
                conn, addr = server_sock.accept()
            except OSError:
                continue

            thread = threading.Thread(target=handle_client, args=(conn, addr), daemon=True)
            thread.start()
    except KeyboardInterrupt:
        print("\n[*] Server shutting down.")
    finally:
        server_sock.close()


if __name__ == "__main__":
    main()