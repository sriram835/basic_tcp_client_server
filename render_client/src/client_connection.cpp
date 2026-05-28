#include "global.h"
#include <arpa/inet.h>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

bool recv_all(int sock, char *buf, int len);
void client_connection() {
  string server_ip = "127.0.0.1";
  int sock = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in server_addr{};
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr);

  int con_res = connect(sock, (sockaddr *)&server_addr, sizeof(server_addr));

  string msg = "REQUEST v1 random_color";

  int len = msg.size();
  int net_len = len;

  send(sock, &net_len, sizeof(net_len), 0);
  send(sock, msg.data(), len, 0);
  net_len = 0;
  recv_all(sock, (char *)&net_len, sizeof(net_len));
  len = net_len;

  std::vector<char> buf(len);
  recv_all(sock, buf.data(), len);

  std::string reply(buf.begin(), buf.end());

  if (reply.rfind("REPLY", 0) == 0) {

    std::istringstream iss(reply);

    std::string command;
    iss >> command;

    std::vector<int> nums;
    int x;

    while (iss >> x) {
      nums.push_back(x);
    }

    if (nums.size() >= 5 && nums[0] == 200) {
      SDL_Color color = {(Uint8)nums[1], (Uint8)nums[2], (Uint8)nums[3], 255};
      change_color(colors, nums[4], color);
    }

    if (nums.size() >= 1 && nums[0] == 404) {
      std::cout << "ERROR not found from server\n";
    }
  }

  close(sock);
}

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
