#pragma once

#include <memory>
#include <string>

#include "../vendor/httplib.h"

class HttpClient {
public:
    explicit HttpClient(const std::string& base_url);
    ~HttpClient();

    std::string get(const std::string& endpoint);
    void post(const std::string& endpoint, const std::string& content);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

