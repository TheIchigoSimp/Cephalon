#include <curl/curl.h>
#include <stdexcept>

class HTTPClient {
    private:
        CURL* handle = nullptr;
    public:
        HTTPClient() :  handle(curl_easy_init()) {
            if(handle == nullptr){
                throw std::runtime_error("Failed to create cURL handler.");
            }
        }

        HTTPClient(const HTTPClient&) = delete;
        HTTPClient& operator=(const HTTPClient&) = delete;

        void download(const char*);

        static size_t writeCallback(
            char* ptr,
            size_t size,
            size_t nmemb,
            void* userdata
        );

        ~HTTPClient() {
            curl_easy_cleanup(handle);
        }
};