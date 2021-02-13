#ifndef LOGGER_FACTORY_H_
#define LOGGER_FACTORY_H_

#include "logging_iface.h"
#include "loggers.h"

class logger_factory {
 public:
  static logger create(const std::string log_conf_file = "") {
    std::ifstream file(log_conf_file);
    if (file.good()) {
      el::Configurations conf(log_conf_file);
      el::Loggers::reconfigureAllLoggers(conf);
    }
    return std::make_shared<easylog>();
  }
};

#endif //LOGGER_FACTORY_H_