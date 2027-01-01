#include<iostream>

#include "http_client.hpp"

size_t HTTPClient::writeCallback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    size_t totalBytes = size*nmemb;

    std::cout.write(ptr, totalBytes);

    if (!std::cout) {
        return 0;
    }

    return totalBytes;
}

void HTTPClient::download(const char* url) {
    CURLcode handlerResult = curl_easy_setopt(handle, CURLOPT_URL, url);

    CURLcode callbackResult = curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, writeCallback);

    if (handlerResult != CURLE_OK || callbackResult != CURLE_OK){
        if(handlerResult != CURLE_OK){
            std::cerr << curl_easy_strerror(handlerResult) << '\n';
            return;
        }
        else{
            std::cerr << curl_easy_strerror(callbackResult) << '\n';
            return;
        }
    }

    CURLcode result = curl_easy_perform(handle);

    if (result != CURLE_OK) {
        std::cerr << curl_easy_strerror(result) << '\n';
        return;
    }

    long response_code = 0;
    CURLcode infoResult = curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &response_code);

    if(infoResult != CURLE_OK){
        std::cerr << curl_easy_strerror(infoResult) << '\n';
        return;
    }

    if (response_code < 200 || response_code >= 300) {
        std::cerr << "HTTP Error: " << response_code << '\n';
        return;
    }
}

