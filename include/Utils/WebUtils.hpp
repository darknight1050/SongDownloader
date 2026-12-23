#pragma once
#include <string>
#include <functional>

namespace WebUtils {

    long Get(std::string url, std::string& val);

    long Get(std::string url, long timeout, std::string& val);

    void GetAsync(std::string url, std::function<void(long, std::string)> finished, std::function<void(float)> progressUpdate = nullptr);

    void GetAsync(std::string url, long timeout, std::function<void(long, std::string)> finished, std::function<void(float)> progressUpdate = nullptr);

}