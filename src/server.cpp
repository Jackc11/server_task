#include "server.hpp"

#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/resource.h>

// Create TCP/UDP socket and bind it
int InitSocket(struct sockaddr_in* servaddr, int sock) {
  int fd = socket(AF_INET, sock, 0);
  if (fd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  const int enable = 1;
  int res = setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(enable));
  if (res == -1) {
    perror("setsockopt(SO_REUSEADDR) failed");
    exit(EXIT_FAILURE);
  }

  res = MakeSocketNonBlocking(fd);
  if (res == -1) {
    exit(EXIT_FAILURE);
  }

  res = bind(fd, (struct sockaddr*)servaddr, sizeof(sockaddr_in));
  if (res == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  return fd;
}

struct sockaddr_in CreateSocketAddress(const char* ip, uint16_t port) {
  struct sockaddr_in servaddr;

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr(ip);
  servaddr.sin_port = htons(port);

  return servaddr;
}

void Server::Listen(const char* ip, uint16_t port) {
  struct sockaddr_in servaddr = CreateSocketAddress(ip, port);
  tcp_fd_ = InitSocket(&servaddr, SOCK_STREAM);
  udp_fd_ = InitSocket(&servaddr, SOCK_DGRAM);

  epoll_handler_.Init(tcp_fd_, udp_fd_);
  epoll_handler_.SetOnConnectHandler([this] () {
    ++total_clients_count_;
    ++current_clients_count_;
  });
  epoll_handler_.SetOnDisconnectHandler([this] () {
    --current_clients_count_;
  });
  cmd_handler_.SetOnShutdownHandler([this] () {
    Close();
  });
  cmd_handler_.SetOnStatsHandler([this] () -> std::pair<uint64_t, uint64_t> {
    return {total_clients_count_, current_clients_count_};
  });
  epoll_handler_.SetOnCommandHandler([this] (const std::string& cmd, std::string& out) {
    cmd_handler_.HandleCommands(cmd, out);
  });

  int res = listen(tcp_fd_, 1000);
  if (res == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  printf("Server started on address %s:%u\n", ip, port);
}

void Server::Run() {
  while (running_) {
    epoll_handler_.HandleEpoll(tcp_fd_, udp_fd_);
  }
}

void Server::Close() {
  running_ = false;
  close(tcp_fd_);
  close(udp_fd_);
  epoll_handler_.Close();
}
