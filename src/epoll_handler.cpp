#include "epoll_handler.hpp"

#include <string>

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

int MakeSocketNonBlocking(int sfd) {
  int flags, s;

  flags = fcntl(sfd, F_GETFL, 0);
  if(flags == -1) {
    perror("fcntl");
    return -1;
  }

  flags |= O_NONBLOCK;
  s = fcntl(sfd, F_SETFL, flags);
  if(s == -1) {
    perror("fcntl");
    return -1;
  }

  return 0;
}

void EPollHandler::Init(int tcp_fd, int udp_fd) {
  epoll_fd_ = epoll_create1(0);
  if (epoll_fd_ == -1) {
    perror("create_epoll1");
    exit(EXIT_FAILURE);
  }

  event_.data.fd = tcp_fd;
  event_.events = EPOLLIN;
  int res = epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, tcp_fd, &event_);
  if (res == -1) {
    perror("epoll_ctl: tcp");
    exit(EXIT_FAILURE);
  }

  event_.data.fd = udp_fd;
  event_.events = EPOLLIN;
  res = epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, udp_fd, &event_);
  if (res == -1) {
    perror("epoll_ctl: udp");
    exit(EXIT_FAILURE);
  }
}

void EPollHandler::HandleEpoll(int tcp_fd, int udp_fd) {
  int nfds = epoll_wait(epoll_fd_, events_, MAX_EVENTS, -1);
  if (nfds == -1) {
    perror("epoll_wait");
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < nfds; i++) {
    if (events_[i].data.fd == tcp_fd) {
      bool res = HandleTcpConnection(tcp_fd);
      if (!res) {
        continue;
      }
    } else if (events_[i].events & EPOLLIN) {
      if (events_[i].data.fd == udp_fd) {
        HandleUdpStream(udp_fd);
      } else {
        HandleTcpStream(i);
      }
    }
  }
}

void EPollHandler::Close() {
  close(epoll_fd_);
}

bool EPollHandler::HandleTcpConnection(int tcp_fd) {
  struct sockaddr_in client_addr;
  socklen_t size = sizeof(client_addr);
  int client_fd = accept(tcp_fd, (struct sockaddr*)&client_addr, &size);
  if (client_fd == -1) {
    if (errno != EAGAIN && errno != EWOULDBLOCK) {
      perror("accept");
    }
    return false;
  }
  MakeSocketNonBlocking(client_fd);
  // Add new connection fd to epoll
  ev_.events = EPOLLIN | EPOLLET;
  ev_.data.fd = client_fd;
  if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, client_fd, &ev_) == -1) {
    perror("epoll_ctl: connfd");
    close(client_fd);
    return false;
  }
  printf("Accepted new connection\n");
  if (on_connect_handler_) on_connect_handler_();

  return true;
}

void EPollHandler::HandleTcpStream(int index) {
  // Handle TCP client data
  int client_fd = events_[index].data.fd;
  char buffer[MAX_LINE];
  int n = read(client_fd, buffer, MAX_LINE);
  if (n == -1) {
    if (errno == EAGAIN || errno == EWOULDBLOCK) {
      // No more data to read currently
    }
    perror("read error");
    close(client_fd);
  } else if (n == 0) {
    // Connection closed by client
    if (on_disconnect_handler_) on_disconnect_handler_();
  } else {
    std::string cmd(buffer, n);
    std::string out;
    if (on_command_handler_) on_command_handler_(cmd, out);
    write(client_fd, out.data(), out.size());
  }
}

void EPollHandler::HandleUdpStream(int udp_fd) {
  char buffer[MAX_LINE];
  struct sockaddr_in client_addr;
  socklen_t size = sizeof(client_addr);
  int n = recvfrom(udp_fd, buffer, MAX_LINE - 1, 0, (struct sockaddr*)&client_addr, &size);
  if (n > 0) {
    std::string cmd(buffer, n);
    std::string out;
    if (on_command_handler_) on_command_handler_(cmd, out);
    sendto(udp_fd, out.data(), out.size(), 0, (struct sockaddr*)&client_addr, sizeof(client_addr));
  }
}
