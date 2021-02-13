#ifndef LOGGERS_H_
#define LOGGERS_H_

#include "logging_iface.h"
#include "easylogging++.h"
#include <iostream>

INITIALIZE_EASYLOGGINGPP

class easylog : public logging_iface {
 public:
  void write_debug_log(std::string_view text) override {
    LOG(DEBUG) << text;
  }
  void write_info_log(std::string_view text) override {
    LOG(INFO) << text;
  }
  void write_warn_log(std::string_view text) override {
    LOG(WARNING) << text;
  }
  void write_error_log(std::string_view text) override {
    LOG(ERROR) << text;
  }
};

class standard_output_logger : public logging_iface {
 public:
  void write_debug_log(std::string_view text) override {
    std::cout << "[DEBUG] " << text << std::endl;
  }
  void write_info_log(std::string_view text) override {
    std::cout << "[INFO] " << text << std::endl;
  }
  void write_warn_log(std::string_view text) override {
    std::cout << "[WARNING] " << text << std::endl;
  }
  void write_error_log(std::string_view text) override {
    std::cout << "[ERROR] " << text << std::endl;
  }
};

#endif //LOGGERS_H_