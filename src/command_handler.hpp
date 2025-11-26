#ifndef _command_handler_hpp_
#define _command_handler_hpp_

#include <stdint.h>
#include <string>
#include <functional>

class CommandHandler {
public:
  using OnStatsHandler = std::function<std::pair<uint64_t, uint64_t>()>;
  using OnShutdownHandler = std::function<void()>;
  CommandHandler() = default;

  void HandleCommands(const std::string& cmd, std::string& out);

  void SetOnStatsHandler(OnStatsHandler func) {
    on_stats_handler_ = func;
  }

  void SetOnShutdownHandler(OnShutdownHandler func) {
    on_shutdown_handler_ = func;
  }

private:
  void FormatStats(std::string& stream);
  void GetFormatedTime(std::string& str);

  OnStatsHandler on_stats_handler_;
  OnShutdownHandler on_shutdown_handler_;
};

#endif // _command_handler_hpp_
