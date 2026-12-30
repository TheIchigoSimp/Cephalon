#include<iostream>
#include<curl/curl.h>

int main() {
    CURLcode result = curl_global_init(CURL_GLOBAL_DEFAULT);
    if(result != CURLE_OK){
        std::cerr << curl_easy_strerror(result) << '\n';
        return 1;
    }

    curl_global_cleanup();
}