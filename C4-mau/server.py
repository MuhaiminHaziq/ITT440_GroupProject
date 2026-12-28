import socket
import threading

BUFFER_SIZE = 1024


def handle_client(conn: socket.socket, addr: tuple[str, int]) -> None:
    client_ip, client_port = addr
    thread_name = threading.current_thread().name
    print(f"[+] Client connected from {client_ip}:{client_port} ({thread_name})")

    recv_buffer = b""
    try:
        while True:
            data = conn.recv(BUFFER_SIZE)
            if not data:
                break

            recv_buffer += data

            # Process every complete newline-delimited message
            while b"\n" in recv_buffer:
                line, recv_buffer = recv_buffer.split(b"\n", 1)
                message = line.decode("utf-8", errors="replace").rstrip("\r")
                if not message:
                    continue

                print(f'[{client_ip}:{client_port}] Received: "{message}"')
                reversed_msg = message[::-1]
                print(f'[{client_ip}:{client_port}] Sending back: "{reversed_msg}"')

                conn.sendall((reversed_msg + "\n").encode("utf-8"))
    except (ConnectionResetError, BrokenPipeError, OSError):
        pass
    finally:
        conn.close()
        print(f"[-] Client {client_ip}:{client_port} disconnected.")


def get_port() -> int:
    while True:
        raw = input("Enter listening port number: ").strip()
        if raw.isdigit():
            port = int(raw)
            if 1 <= port <= 65535:
                return port
        print("Please enter a valid port number (1-65535).")


def main() -> None:
    port = get_port()

    server_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server_sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

    try:
        server_sock.bind(("0.0.0.0", port))
        server_sock.listen(5)
        server_sock.settimeout(1.0)  # Keeps Ctrl+C responsive across OSes
        print(f"[*] Python Server listening on port {port}...")

        while True:
            try:
                conn, addr = server_sock.accept()
            except socket.timeout:
                continue

            conn.settimeout(None)  # Ensure client recv() stays blocking
            worker = threading.Thread(
                target=handle_client,
                args=(conn, addr),
                daemon=True,
            )
            worker.start()
    except KeyboardInterrupt:
        print("\n[*] Server shutting down...")
    finally:
        server_sock.close()


if __name__ == "__main__":
    main()
