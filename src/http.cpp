#include <stdexcept>

#include "../include/http.hpp"
#include "../vendor/httplib.h"

struct HttpClient::Impl {
  httplib::Client cli;
  explicit Impl(const std::string& base_url) : cli(base_url) {
    cli.set_connection_timeout(5, 0);  // 5 seconds
    cli.set_read_timeout(5, 0);
  }
};

HttpClient::HttpClient(const std::string& base_url)
    : impl_(std::make_unique<Impl>(base_url)) {}

HttpClient::~HttpClient() = default;

std::string HttpClient::get(const std::string& endpoint) {
  if (auto res = impl_->cli.Get(endpoint)) {
    return res->body;
  } else {
    throw std::runtime_error("GET failed: " + httplib::to_string(res.error()));
  }
}

void HttpClient::post(const std::string& endpoint, const std::string& content) {
  auto res = impl_->cli.Post(endpoint, content, "application/json");
  if (!res) {
    throw std::runtime_error("POST failed: " + httplib::to_string(res.error()));
  }
}

