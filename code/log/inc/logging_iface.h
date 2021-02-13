#ifndef LOGGING_FACILITY_H_
#define LOGGING_FACILITY_H_

#include <memory>
#include <string_view>

class logging_iface {
 public:
  virtual ~logging_iface() = default;
  virtual void write_debug_log(std::string_view text) = 0;
  virtual void write_info_log(std::string_view text) = 0;
  virtual void write_warn_log(std::string_view text) = 0;
  virtual void write_error_log(std::string_view text) = 0;
};

using logger = std::shared_ptr<logging_iface>;

#endif //LOGGING_FACILITY_H_