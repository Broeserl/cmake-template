#include "dummy.h"
#include <iostream>
#include <ini.h>

void dummy::test ()
{
  std::cout << "Test\n";
}

int dummy::return_10() {
  return 10;
}

std::string dummy::read_config(const std::string &path) {
  ini config;
  if (config.read(path) == 0) {
    auto content = config.get_string("settings", "conf-file-content", "default text");
    return content;
  }
  return "conf file not found!";
}