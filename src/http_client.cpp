#include<iostream>

#include "http_client.hpp"

HTTPClient::HTTPClient() :  handle(curl_easy_init()) {
    if(handle == nullptr){
       throw std::runtime_error("Failed to create cURL handler.");
    }
}

std::size_t HTTPClient::writeCallback(char* ptr, std::size_t size, std::size_t nmemb, void* userdata) {
    FileWriter* writer = static_cast<FileWriter*>(userdata);

    if(writer == nullptr){
        return 0;
    }

    std::size_t totalBytes = size*nmemb;
    
    if(!writer->write(ptr, totalBytes)){
        return 0;
    };

    return totalBytes;
}

void HTTPClient::download(const char* url, FileWriter* fileWriter) {
    CURLcode handlerResult = curl_easy_setopt(handle, CURLOPT_URL, url);

    CURLcode callbackResult = curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, writeCallback);
    CURLcode fileWriterResult = curl_easy_setopt(handle, CURLOPT_WRITEDATA, fileWriter);

    curl_easy_setopt(handle, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode failedCurl = curl_easy_setopt(handle, CURLOPT_FAILONERROR, 1L);

    if(handlerResult != CURLE_OK){
        std::cerr << curl_easy_strerror(handlerResult) << '\n';
        return;
    }
    else if(callbackResult != CURLE_OK){
        std::cerr << curl_easy_strerror(callbackResult) << '\n';
        return;
    }
    else if(fileWriterResult != CURLE_OK){
        std::cerr << curl_easy_strerror(fileWriterResult) << '\n';
        return;
    }else if(failedCurl != CURLE_OK){
        std::cerr << curl_easy_strerror(failedCurl) << '\n';
        return;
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
}

HTTPClient::~HTTPClient() {
        curl_easy_cleanup(handle);
    }
