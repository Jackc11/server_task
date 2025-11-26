#ifndef _application_hpp_
#define _application_hpp_

#include "server.hpp"

class Application {
public:
  Application() = default;

  void Run(const char *ip, uint16_t port);

private:
  Server server_;
};

#endif // _application_hpp_
