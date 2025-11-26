#include "application.hpp"

int main(int argc, char** argv) {
  if (argc < 2) {
    printf("Usage: %s <ip> <port>\n", argv[0]);
    return -1;
  }

  Application app;
  app.Run(argv[1], atoi(argv[2]));
}
