import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.net.Socket;
import java.util.Scanner;

public class Client {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        
        System.out.print("Enter server IP address: ");
        String ip = input.nextLine().trim();

        int port;
        System.out.print("Enter server port number: ");
        try {
            port = Integer.parseInt(input.nextLine().trim());
            if (port < 1 || port > 65535) throw new NumberFormatException();
        } catch (NumberFormatException e) {
            System.out.println("Invalid port number");
            return;
        }

        
        try (Socket socket = new Socket(ip, port);
             PrintWriter out = new PrintWriter(socket.getOutputStream(), true);
             BufferedReader in = new BufferedReader(
                     new InputStreamReader(socket.getInputStream()))) {

            System.out.println("Connected to " + ip + ":" + port);

            while (true) {
                
                System.out.print("\nEnter text (or 'exit' to quit): ");
                if (!input.hasNextLine()) break;
                String text = input.nextLine();
                if (text.equalsIgnoreCase("exit")) break;
                if (text.isEmpty()) {
                    System.out.println("Please type something first");
                    continue;
                }

                
                out.print(text + "\n");
                out.flush();

                
                String reply = in.readLine();
                if (reply == null) {
                    System.out.println("Server closed the connection");
                    break;
                }
                System.out.println("Reply from server: " + reply);
            }
        } catch (IOException e) {
            System.out.println("Connection error: " + e.getMessage());
        }

        System.out.println("Connection terminated. Goodbye!");
    }
}
