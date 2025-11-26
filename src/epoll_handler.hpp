#ifndef _epoll_handler_hpp_
#define _epoll_handler_hpp_

#include <functional>
#include <string>

#include <sys/epoll.h>

constexpr int MAX_EVENTS = 10000;
constexpr int MAX_LINE = 1024;

int MakeSocketNonBlocking(int sfd);

class EPollHandler {
public:
  using OnConnectHandler = std::function<void()>;
  using OnDisconnectHandler = std::function<void()>;
  using OnCommandHandler = std::function<void(const std::string&, std::string&)>;
  EPollHandler() = default;

  void Init(int tcp_fd, int udp_fd);
  void HandleEpoll(int tcp_fd, int udp_fd);
  void Close();

  void SetOnConnectHandler(OnConnectHandler func) {
    on_connect_handler_ = func;
  }

  void SetOnDisconnectHandler(OnDisconnectHandler func) {
    on_disconnect_handler_ = func;
  }

  void SetOnCommandHandler(OnCommandHandler func) {
    on_command_handler_ = func;
  }
  
private:
  bool HandleTcpConnection(int tcp_fd);
  void HandleTcpStream(int index);
  void HandleUdpStream(int udp_fd);

  OnConnectHandler on_connect_handler_;
  OnDisconnectHandler on_disconnect_handler_;
  OnCommandHandler on_command_handler_;

  int epoll_fd_ = -1;
  struct epoll_event event_;
  struct epoll_event ev_, events_[MAX_EVENTS];
};

#endif // _epoll_handler_hpp_
