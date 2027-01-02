#include<iostream>
#include <string>

#include<curl/curl.h>
#include<http_client.hpp>
#include<filewriter.hpp>

int main() {
    CURLcode result = curl_global_init(CURL_GLOBAL_DEFAULT);
    if(result != CURLE_OK){
        std::cerr << curl_easy_strerror(result) << '\n';
        return 1;
    }

    {
        std::string URL;
        std::cout<<"Enter URL: ";
        std::cin>>URL;
        
        HTTPClient client;

        FileWriter writer("downloaded_file");

        client.download(URL.c_str(), &writer);
    }

    curl_global_cleanup();
}