const net = require("net");
const readline = require("readline");

const rl = readline.createInterface({
  input: process.stdin,
  output: process.stdout,
});

function ask(question) {
  return new Promise((resolve) => rl.question(question, resolve));
}

async function main() {
  let host = "";
  while (!host) {
    host = (await ask("Enter Server IP address: ")).trim();
  }

  let port;
  while (true) {
    const rawPort = (await ask("Enter Server Port number: ")).trim();
    const parsed = Number(rawPort);
    if (Number.isInteger(parsed) && parsed >= 1 && parsed <= 65535) {
      port = parsed;
      break;
    }
    console.log("Please enter a valid port number (1-65535).");
  }

  const client = new net.Socket();
  client.setEncoding("utf8");

  let recvBuffer = "";
  let isExiting = false;
  let closed = false;

  const promptUser = async () => {
    while (!closed) {
      const input = await ask("\nEnter message (or type 'exit' to quit): ");
      if (closed) return;

      const message = input.replace(/\r?\n$/, "");

      if (message === "exit") {
        isExiting = true;
        client.end();
        return;
      }

      // Skip blank lines so clients don't hang against servers that ignore them
      if (message.length === 0) {
        continue;
      }

      client.write(message + "\n");
      return;
    }
  };

  client.connect(port, host, () => {
    console.log(`[+] Connected to server ${host}:${port}`);
    promptUser();
  });

  client.on("data", (chunk) => {
    recvBuffer += chunk;

    let newlineIndex;
    let gotReply = false;
    while ((newlineIndex = recvBuffer.indexOf("\n")) !== -1) {
      const reply = recvBuffer.slice(0, newlineIndex).replace(/\r$/, "");
      recvBuffer = recvBuffer.slice(newlineIndex + 1);
      console.log(`Server reply: ${reply}`);
      gotReply = true;
    }

    if (gotReply && !closed && !isExiting) {
      promptUser();
    }
  });

  client.on("error", (err) => {
    console.error(`[-] Connection error: ${err.message}`);
  });

  client.on("close", (hadError) => {
    closed = true;
    if (isExiting) {
      console.log("[*] Connection terminated.");
    } else if (!hadError) {
      console.log("\n[-] Server closed connection.");
    }
    rl.close();
    process.exit(hadError ? 1 : 0);
  });
}

main();
