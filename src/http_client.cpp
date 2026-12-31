#include<iostream>

#include "http_client.hpp"

void HTTPClient::download(const char* url) {
    curl_easy_setopt(handle, CURLOPT_URL, url);

    CURLcode result = curl_easy_perform(handle);

    if (result != CURLE_OK) {
        std::cerr << curl_easy_strerror(result) << '\n';
    }
}