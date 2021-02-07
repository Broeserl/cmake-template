#include "ini.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>

using std::string;

inline void ltrim(string &s) {
  s.erase(s.begin(), std::find_if(s.begin(), s.end(),
                                  [](const int ch) {
                                    return !std::isspace(ch);
                                  }));
}

inline void rtrim(string &s) {
  s.erase(std::find_if(s.rbegin(), s.rend(),
                       [](const int ch) {
                         return !std::isspace(ch);
                       }).base(), s.end());
}

inline void trim(string &s) {
  rtrim(s);
  ltrim(s);
}

inline std::string ltrimmed(string s) {
  ltrim(s);
  return s;
}

inline std::string rtrimmed(string s) {
  rtrim(s);
  return s;
}

inline std::string trimmed(string s) {
  trim(s);
  return s;
}

class ini_line : public string {
 public:
  enum class type {
    none,
    unknown,
    comment,
    section,
    key_value
  };

  type parse(std::string &key, std::string &value, bool ignore_comment = true) const;
  static bool whitechar(const char c) {
    return (c == ' ' || c == '\r' || c == '\t');
  }
  static bool devider(const char c) {
    return c == '=' || whitechar(c);
  }
  static bool nowhitechar(const char c) {
    return !whitechar(c);
  }
  static bool oneof(const char c, const std::string &filter) {
    for (auto cmp : filter) {
      if (c == cmp)
        return true;
    }
    return false;
  }
  static bool noneof(const char c, const std::string &filter) {
    for (auto cmp : filter) {
      if (c == cmp)
        return false;
    }
    return true;
  }
  template<class ITER, class PRED>
  static void skip(ITER &it, const ITER end, PRED pred) {
    while (it != end && pred(*it))
      ++it;
  }
  template<class ITER>
  static void skipuntil(ITER &it, const ITER end, const char *filter) {
    while (it != end && noneof(*it, filter))
      ++it;
  }
};

ini_line::type ini_line::parse(string &key, string &value, const bool ignore_comment) const {
  const auto result = type::none;

  auto first = begin();
  skip(first, end(), whitechar);
  if (first != end()) {
    switch (*first) {
      case ';':
      case '#':
        if (ignore_comment)
          return type::none;
        key = *this;
        return type::comment;

      case '[': {
        skip(++first, end(), whitechar);
        auto last = first;
        skipuntil(last, end(), " \t\r\n]");
        auto it = last;
        if (it != end()) {
          if (*it == ']') {
            key = string(first, last);
            return type::section;
          }

          skip(it, end(), whitechar);
          if (it != end() && *it == ']') {
            key = string(first, last);
            return type::section;
          }
        }
      }
        return type::unknown;

      default: {
        auto last = first;
        skipuntil(last, end(), "= \t\r\n");
        if (last != end()) {
          key = string(first, last);
          value.clear();
          first = last;
          skip(first, end(), whitechar);
          if (first != end()) {
            if (*first == '=') {
              ++first;
              skip(first, end(), whitechar);
              last = first;
              skipuntil(last, end(), ";#\r\n");
              value = string(first, last);
            }
          }
        } else {
          key = string(first, last);
          value.clear();
        }
      }
        return type::key_value;
    }
  }

  return result;
}

inline std::istream &operator>>(std::istream &str, ini_line &line) {
  return std::getline(str, line);
}
inline std::ostream &operator<<(std::ostream &str, const ini_line &line) {
  return str << static_cast<const std::string &>(line);
}

ini::ini()
    : m_error(noError) {
}

ini::ini(const string &filepath)
    : m_error(noError) {
  read(filepath);
}

string ini::get_string(const string &section, const string &key, const string &default_value) const {
  const auto it = m_ini.find(make_key(section, key));
  return it != m_ini.end() ? it->second : default_value;
}

std::vector<string> ini::get_seperated_strings(const string &section,
                                               const string &key,
                                               const string &delimiter,
                                               const string &default_value) const {
  std::vector<string> entries;

  auto line = get_string(section, key, default_value);

  auto it = line.begin();
  while (it != line.end()) {
    const auto start = it;
    ini_line::skipuntil<string::iterator>(it, line.end(), delimiter.c_str());
    string entry(start, it);
    trim(entry);
    if (!entry.empty())
      entries.push_back(entry);

    if (it != line.end())
      ++it;
  }

  return entries;
}

int ini::get_int(const string &section, const string &key, const int default_value) const {
  const auto it = m_ini.find(make_key(section, key));
  if (it == m_ini.end())
    return default_value;

  const auto value = it->second.c_str();
  char *end;
  const auto n = strtol(value, &end, 0);
  return end > value ? n : default_value;
}

unsigned int ini::get_unsigned_int(const string &section, const string &key, const unsigned int default_value) const {
  const auto it = m_ini.find(make_key(section, key));
  if (it == m_ini.end())
    return default_value;

  const auto value = it->second.c_str();
  char *end;
  const auto n = strtoul(value, &end, 0);
  return end > value ? n : default_value;
}

double ini::get_double(const string &section, const string &key, const double default_value) const {
  const auto it = m_ini.find(make_key(section, key));
  if (it == m_ini.end())
    return default_value;

  const auto value = it->second.c_str();
  char *end;
  const auto n = to_double(value, &end);

  return end > value ? n : default_value;
}

float ini::get_float(const string &section, const string &key, const float default_value) const {
  const auto it = m_ini.find(make_key(section, key));
  if (it == m_ini.end())
    return default_value;

  const auto value = it->second.c_str();
  char *end;
  const auto n = to_float(value, &end);

  return end > value ? n : default_value;
}

bool ini::get_bool(const string &section, const string &key, const bool default_value) const {
  const auto it = m_ini.find(make_key(section, key));
  if (it == m_ini.end())
    return default_value;

  auto valstr = it->second;
  std::transform(valstr.begin(), valstr.end(), valstr.begin(), ::tolower);
  if (valstr == "true" || valstr == "yes" || valstr == "on" || valstr == "1")
    return true;

  if (valstr == "false" || valstr == "no" || valstr == "off" || valstr == "0")
    return false;

  return default_value;
}

std::vector<std::string> ini::get_section_keys(const std::string &section) const {
  std::vector<std::string> result;

  for (auto &entry : m_ini) {
    auto end = entry.first.begin();
    ini_line::skipuntil(end, entry.first.end(), "/");
    if (std::string(entry.first.begin(), end) == section)
      result.emplace_back(++end, entry.first.end());
  }

  return result;
}

string ini::make_key(const string &section, const string &key) {
  return section + "/" + key;
}

void ini::split_key(const std::string &mapkey, std::string &section, std::string &key) {
  auto end = mapkey.begin();
  ini_line::skipuntil(end, mapkey.end(), "/");
  section = string(mapkey.begin(), end);
  key = string(++end, mapkey.end());
}

int ini::read(const std::string &filepath, const bool bSetFilePath) {
  if (bSetFilePath)
    m_filepath = filepath;

  std::ifstream file;
  file.open(filepath.c_str());
  if (file.is_open()) {
    ini_line line;
    string key, value;
    string section;
    auto nLine = 0;
    while (!file.eof()) {
      file >> line;
      ++nLine;
      switch (line.parse(key, value, true)) {
        case ini_line::type::section:section = key;
          break;
        case ini_line::type::key_value:m_ini[make_key(section, key)] = value;
          break;
        case ini_line::type::unknown:m_error = nLine;
          return m_error;
        case ini_line::type::none: break;
        case ini_line::type::comment: break;
        default:;
      }
    }
  } else {
    m_error = fileError;
    return m_error;
  }

  return noError;
}

int ini::write(const std::string &filepath) const {
  std::ofstream file;
  file.open(filepath);
  if (file.is_open()) {
    std::string section, lastSection, key;
    bool bFirstSection = true;
    for (const auto &it : m_ini) {
      split_key(it.first, section, key);
      if (section != lastSection) {
        lastSection = section;
        file << (bFirstSection ? "[" : "\n[") << section << "]\n";
        bFirstSection = false;
      }
      file << key;
      if (!it.second.empty())
        file << "=" << it.second;
      file << "\n";
    }
  } else {
    m_error = fileError;
    return m_error;
  }

  return noError;
}

double ini::to_double(const char *str, char **end) {
  return numeric_cast<double>(str, end);
}

float ini::to_float(const char *str, char **end) {
  return numeric_cast<float>(str, end);
}

bool ini::is_digit(const char c) {
  return c >= '0' && c <= '9';
}