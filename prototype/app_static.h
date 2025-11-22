#include <iostream>
#include <regex>
#include <unordered_map>

#ifndef APP_STATIC_H
#define APP_STATIC_H

class MyClass {
public:
    static int myStaticVar1;
    static std::string myStaticVar2;
    // More variables...

    static void Init() {
        myStaticVar1 = 42;
        myStaticVar2 = "Hello, World!";
        // Initialize more variables...
    }
};

// Define and initialize outside the class
int MyClass::myStaticVar1;
std::string MyClass::myStaticVar2;
// More variables...

// Call the Init function at the start of main
int main() {
    MyClass::Init();
    // Rest of your code...
    return 0;
}

class app_static
{
public:
    app_static();
    static std::unordered_map<std::string, bool> latest_map;
    static std::unordered_map<std::string, FLAGS> action_map;
    const static std::regex tag_e(R"(\S+)"), x_e(R"(\.x)"), d_e(R"(\.)"), sym_e(R"(>=|<=|[~^=><])"), r(
                                                                                                         R"(^(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(?:-((?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(?:\.(?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(?:\+([0-9a-zA-Z-]+(?:\.[0-9a-zA-Z-]+)*))?$)");

};

#endif // APP_STATIC_H
