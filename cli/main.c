#include <stdio.h>
#include <curl/curl.h>

int main()
{
    printf("Requesting color set to server...\n");

	CURL *curl;

	CURLcode res = curl_global_init(CURL_GLOBAL_ALL);
	if (res != CURLE_OK)
		return -1;

	curl = curl_easy_init();
	if (!curl)
		return -1;

	curl_easy_setopt(curl, CURLOPT_URL, "localhost:8080/colors");

	res = curl_easy_perform(curl);
	if (res != CURLE_OK)
	    fprintf(stderr, "curl_easy_perform() failed: %s\n",
              curl_easy_strerror(res));
	
	curl_easy_cleanup(curl);
	curl_global_cleanup();

    return 0;
}
