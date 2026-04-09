#pragma once
#include <iostream>
#include <string>
namespace edge {
inline void info(const std::string& s){ std::cout << "[INFO] " << s << std::endl; }
inline void warn(const std::string& s){ std::cerr << "[WARN] " << s << std::endl; }
inline void err (const std::string& s){ std::cerr << "[ERR ] " << s << std::endl; }
}
