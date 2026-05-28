#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <random>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

using namespace std;

bool recv_all(int sock, char *buf, int len);
int random_int(int min, int max);

int main() {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);

  int opt = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt,
             sizeof(opt)); // avoid "address in use" on restart

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(8080);
  bind(server_fd, (sockaddr *)&addr, sizeof(addr));
  listen(server_fd, 5);

  while (true) { // keep accepting new clients
    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (sockaddr *)&client_addr, &client_len);

    int len = 0;
    recv_all(client_fd, (char *)&len, sizeof(len));

    vector<char> buf(len);
    recv_all(client_fd, buf.data(), len);

    string request(buf.begin(), buf.end());

    if (request.rfind("REQUEST", 0) == 0) {
      istringstream iss(request);
      string command, version, req_type;
      iss >> command >> version >> req_type;

      if (version == "v1" && req_type == "random_color") {
        int color1 = random_int(0, 255);
        int color2 = random_int(0, 255);
        int color3 = random_int(0, 255);
        int index = random_int(0, 99);
        string msg = "REPLY 200 " + to_string(color1) + " " +
                     to_string(color2) + " " + to_string(color3) + " " +
                     to_string(index);
        int msg_len = msg.size();
        send(client_fd, &msg_len, sizeof(msg_len), 0);
        send(client_fd, msg.data(), msg_len, 0);
      }
    }

    close(client_fd); // done with this client, loop back to accept()
  }

  close(server_fd);
}

/*
int main() {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(8080);

  int bind_res = bind(server_fd, (sockaddr *)&addr, sizeof(addr));
  listen(server_fd, 5);

  sockaddr_in client_addr{};
  socklen_t client_len = sizeof(client_addr);
  int client_fd = accept(server_fd, (sockaddr *)&client_addr, &client_len);
  int len = 0;
  vector<char> buf;
  recv_all(client_fd, (char *)&len, sizeof(len));
  recv_all(client_fd, buf.data(), len);

  string request(buf.begin(), buf.end());

  if (request.rfind("REQUEST", 0) == 0) {
    istringstream iss(request);
    string command;
    iss >> command;

    string version;
    iss >> version;

    if (strcmp(version.c_str(), "v1") == 0) {
      string req_type;
      iss >> req_type;

      if (strcmp(req_type.c_str(), "random_color") == 0) {

        int color1 = random_int(0, 255);
        int color2 = random_int(0, 255);
        int color3 = random_int(0, 255);
        int index = random_int(0, 99);

        string msg = "REPLY " + to_string(color1) + " " + to_string(color2) +
                     " " + to_string(color3) + " " + to_string(index);

        int len = msg.size();
        send(client_fd, &len, sizeof(len), 0);
        send(client_fd, msg.data(), len, 0);
      }
    }
  }

  close(client_fd);
  close(server_fd);
}


*/
bool recv_all(int sock, char *buf, int len) {
  int total = 0;

  while (total < len) {
    int r = recv(sock, buf + total, len - total, 0);
    if (r <= 0)
      return false;
    total += r;
  }

  return true;
}

int random_int(int min, int max) {
  static std::mt19937 rng(std::random_device{}());
  std::uniform_int_distribution<int> dist(min, max);
  return dist(rng);
}
