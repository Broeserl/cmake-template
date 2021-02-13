#include "dummy.h"
#include "logger_factory.h"

int main (int argc, char *argv[]) {

  auto log = logger_factory::create("../../conf/logging.conf");

  dummy::test();

  auto content = dummy::read_config("../../conf/app.conf");

  log->write_info_log(content);
  
  return 0;
}