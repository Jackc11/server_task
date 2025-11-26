#include "command_handler.hpp"

#include <iostream>
#include <time.h>
#include <string.h>

void CommandHandler::HandleCommands(const std::string& cmd, std::string& out) {
  std::cout << cmd << std::endl;
  if (!cmd.empty() && cmd[0] == '/') {
    if (strncmp(cmd.data(), "/time", 5) == 0) {
      GetFormatedTime(out);
      return;
    } else if (strncmp(cmd.data(), "/stats", 6) == 0) {
      printf("Stats\n");
      FormatStats(out);
      return;
    } else if (strncmp(cmd.data(), "/shutdown", 9) == 0) {
      if (on_shutdown_handler_) on_shutdown_handler_();
      return;
    } else {
      printf("Or here\n");
      out = cmd;
    }
  } else {
    printf("We are here\n");
    out = cmd;
  }
}

void CommandHandler::FormatStats(std::string& stream) {
  auto [total_count, current_count] = on_stats_handler_();
  stream = "{\"total_client_count\":" + std::to_string(total_count) + ",\"current_client_count\":" + std::to_string(current_count) + "}"; 
}

void CommandHandler::GetFormatedTime(std::string& str) {
  time_t rawtime;
  struct tm *timeinfo;

  time(&rawtime);
  timeinfo = localtime(&rawtime);
  char buffer[80];  // buffer to hold formatted string

  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
  str = std::string(buffer, sizeof(buffer));
}
