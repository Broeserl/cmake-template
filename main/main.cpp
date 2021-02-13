#include <iostream>
#include "dummy.h"
#include "logger_factory.h"

int main (int argc, char *argv[]) {

  auto log = logger_factory::create("../../conf/logging.conf");

  dummy::test();

   log->write_info_log("Hello World!");
  
  return 0;
}