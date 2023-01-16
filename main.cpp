#include <iostream>
#include "wfrest/HttpServer.h"
#include "wfrest/json.hpp"
#include <iostream>
#include <string>
#include <chrono>
#include <string_view>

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

void FunctionWithString(const std::string &string) {
}

void FunctionWithString(const std::string_view &stringView) {
}

int main() {

    {
        Timer timer("std::string");
        for (int i = 0; i < 1000000; i++) {
            std::string name = "Yang Xunwu";
            std::string firstName = name.substr(0, 4);
            std::string lastName = name.substr(4, 9);
            FunctionWithString(firstName);
            FunctionWithString(lastName);
        }
    }

    {
        Timer timer("std::string_view");
        for (int i = 0; i < 1000000; i++) {
            const char *name = "Yang Xunwu";
            std::string_view firstName = std::string_view(name, 4);
            auto ss = name + 4;
            std::string_view lastName = std::string_view(name + 4, 9);
            FunctionWithString(firstName);
            FunctionWithString(lastName);
        }
    }


    HttpServer svr;

    // curl -v http://ip:port/json1
    svr.GET("/json1", [](const HttpReq *req, HttpResp *resp) {
        Json json;
        json["test"] = 123;
        json["json"] = "test json";
        resp->Json(json);
    });

    // curl -v http://ip:port/json2
    svr.GET("/json2", [](const HttpReq *req, HttpResp *resp) {
        std::string valid_text = R"(
        {
            "numbers": [1, 2, 3]
        }
        )";
        resp->Json(valid_text);
    });

    // curl -v http://ip:port/json3
    svr.GET("/json3", [](const HttpReq *req, HttpResp *resp) {
        std::string invalid_text = R"(
        {
            "strings": ["extra", "comma", ]
        }
        )";
        resp->Json(invalid_text);
    });
    svr.GET("/json5", [](const HttpReq *req, HttpResp *resp) {
        std::string innnerText = R"(
        {
            "numbers": [1, 2, 3]
        })";
        resp->Json(innnerText);
    });

    // recieve json
    //   curl -X POST http://ip:port/json4
    //   -H 'Content-Type: application/json'
    //   -d '{"login":"my_login","password":"my_password"}'
    svr.POST("/json4", [](const HttpReq *req, HttpResp *resp) {
        if (req->content_type() != APPLICATION_JSON) {
            resp->String("NOT APPLICATION_JSON");
            return;
        }
        fprintf(stderr, "Json : %s", req->json().dump(4).c_str());
    });

    if (svr.start(8888) == 0) {
        getchar();
        svr.stop();
    } else {
        fprintf(stderr, "Cannot start server");
        exit(1);
    }
    return 0;
}
