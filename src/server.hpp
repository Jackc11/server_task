#ifndef _server_hpp_
#define _server_hpp_

#include <stdint.h>

#include "epoll_handler.hpp"
#include "command_handler.hpp"

class Server {
public:
  Server() = default;

  void Listen(const char* ip, uint16_t port);
  void Run();
  void Close();

private:
  int udp_fd_ = -1;
  int tcp_fd_ = -1;

  uint64_t total_clients_count_ = 0;
  uint64_t current_clients_count_ = 0;
  
  bool running_ = true;

  EPollHandler epoll_handler_;
  CommandHandler cmd_handler_;
};

#endif // _server_hpp_
