#pragma once

#include <curl/curl.h>
#include <stdexcept>
#include <cstddef>

#include<filewriter.hpp>

class HTTPClient {
    private:
        CURL* handle = nullptr;
    public:
        HTTPClient();

        HTTPClient(const HTTPClient&) = delete;
        HTTPClient& operator=(const HTTPClient&) = delete;

        void download(const char*, FileWriter*);

        static std::size_t writeCallback(
            char* ptr,
            std::size_t size,
            std::size_t nmemb,
            void* userdata
        );

        ~HTTPClient();
};