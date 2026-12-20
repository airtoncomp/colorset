#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <curl/curl.h>

#include "request.h"

size_t process_response(char *data, size_t size, size_t nmemb, void *userp)
{
    (void) size;
    size_t realsize = nmemb;
    struct raw_data *raw = (struct raw_data *) userp;

    char *ptr = realloc(raw->data, raw->sz + realsize + 1);
    if(!ptr)
        return 0;  /* out of memory */

    raw->data = ptr;
    memcpy(&(raw->data[raw->sz]), data, realsize);
    raw->sz += realsize;
    raw->data[raw->sz] = 0;

    return realsize;
}

int make_get_request(struct raw_data *raw)
{
	CURL *curl;

	CURLcode res = curl_global_init(CURL_GLOBAL_ALL);
	if (res != CURLE_OK)
		return -1;

	curl = curl_easy_init();
	if (!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        curl_global_cleanup();
		return -1;
    }

	curl_easy_setopt(curl, CURLOPT_URL, "localhost:8080/colors");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, process_response);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, raw);

	res = curl_easy_perform(curl);
	if (res != CURLE_OK) {
	    fprintf(stderr, "curl_easy_perform() failed: %s\n",
              curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return -1;
    }
	
	curl_easy_cleanup(curl);
	curl_global_cleanup();

    return 0;
}
