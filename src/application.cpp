#include "application.hpp"

void Application::Run(const char *ip, uint16_t port) {
  server_.Listen(ip, port);
  server_.Run();
}
