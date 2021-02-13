#ifndef _DUMMY_H_
#define _DUMMY_H_

#include <string>

class dummy {
 public:
  static void test();
  static int return_10();
  static std::string read_config(const std::string& path);
};

#endif //_DUMMY_H_
