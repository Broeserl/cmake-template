#ifndef CAN2GNSS_GATEWAY_CODE_INI_INC_INI_H_
#define CAN2GNSS_GATEWAY_CODE_INI_INC_INI_H_

#include <map>
#include <vector>
#include <string>
#include <sstream>

class ini {
 public:
  enum error {
    fileError = -1,
    noError
  };

 public:
  ini();
  ini(const std::string &filepath);

  int getError() const    // returns fileError, noError or line number
  {
    const auto e = m_error;
    m_error = noError;
    return e;
  }

  std::string &operator()(const std::string &section, const std::string &key) {
    return m_ini[make_key(section, key)];
  }

  std::string get_string(const std::string &section, const std::string &key, const std::string &default_value) const;
  std::vector<std::string> get_seperated_strings(const std::string &section, const std::string &key, const std::string &
  delimiter, const std::string &default_value) const;
  int get_int(const std::string &section, const std::string &key, int default_value) const;
  unsigned int get_unsigned_int(const std::string &section, const std::string &key, unsigned int default_value) const;
  double get_double(const std::string &section, const std::string &key, double default_value) const;
  float get_float(const std::string &section, const std::string &key, float default_value) const;
  bool get_bool(const std::string &section, const std::string &key, bool default_value) const;

  std::vector<std::string> get_section_keys(const std::string &section) const;

  template<class T>
  void set(const std::string &section, const std::string &key, const T value) {
    m_ini[make_key(section, key)] = (std::ostringstream() << value).str();
  }

  int read() {
    return read(m_filepath, false);
  }
  int read(const std::string &filepath, bool bSetFilePath = true);

  int write() const {
    return write(m_filepath);
  }
  int write(const std::string &filepath) const;

  template<typename T>
  static T numeric_cast(const char *str, char **end);
  static double to_double(const char *str, char **end);
  static float to_float(const char *str, char **end);
  static bool is_digit(char c);

 protected:
  std::string m_filepath;
  mutable int m_error;
  std::map<std::string, std::string> m_ini;

  static std::string make_key(const std::string &section, const std::string &key);
  static void split_key(const std::string &mapkey, std::string &section, std::string &key);
};

template<>
inline void ini::set(const std::string &section, const std::string &key, const bool value) {
  m_ini[make_key(section, key)] = (value ? "true" : "false");
}

template<typename T>
T ini::numeric_cast(const char *str, char **end) {
  if (end)
    *end = const_cast<char *>(&str[0]);

  if (!str || !str[0])
    return 0;

  double integral = 0;
  double fraction = 0;

  size_t index = 0;
  while (str[index] == ' ')
    ++index;

  auto negative = false;
  switch (str[index]) {
    case '-':negative = true;
    case '+':++index;
      break;

    default:;
  }

  while (str[index] == ' ')
    ++index;

  auto digitFound = false;
  while (str[index] && is_digit(str[index])) {
    digitFound = true;

    integral *= 10;
    integral += (str[index] - '0');
    ++index;
  }

  if (str[index] == '.') {
    ++index;

    T digitFactor = 1;
    while (str[index] && is_digit(str[index])) {
      digitFound = true;

      digitFactor /= 10;
      fraction += (T(str[index] - '0') * digitFactor);
      ++index;
    }
  }

  if (end && digitFound) {
    *end = const_cast<char *>(&str[index]);
  }

  return T(negative ? -(integral + fraction) : (integral + fraction));
}

#endif //CAN2GNSS_GATEWAY_CODE_INI_INC_INI_H_