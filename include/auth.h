#pragma once

#include <string>

class Auth {
public:
    static bool fileExists();
    static void initialize();
    static bool login();

private:
    static std::string sha256(const std::string& text);
    static std::string makeSalt();
};