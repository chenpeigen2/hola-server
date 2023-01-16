#include <iostream>
#include "wfrest/HttpServer.h"
#include "wfrest/json.hpp"
#include <iostream>
#include <string>
#include <chrono>
#include <string_view>

#include "proxy.h"

using namespace wfrest;
using Json = nlohmann::json;

//计时器
class Timer {
private:
    std::string title;
    std::chrono::high_resolution_clock::time_point m_start, m_stop;
public:
    Timer(const std::string &title) : title(title) {
        m_start = std::chrono::high_resolution_clock::now();
    }

    ~Timer() {
        stop();
    }

    void stop() {
        m_stop = std::chrono::high_resolution_clock::now();
        std::chrono::milliseconds ms = std::chrono::duration_cast<std::chrono::milliseconds>(m_stop - m_start);
        std::cout << title << " " << (ms.count()) * 0.001 << "s\n";
    }
};


int main() {


    proxy.makeRouter(); // make a router
    proxy.start(); // start the server

    return 0;
}
