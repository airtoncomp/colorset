#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#include "request.h"

int main()
{
    printf("Requesting color set to server...\n");

    struct raw_data raw = {0};
    if (make_get_request(&raw) < 0 )
        return -1;

     
    return 0;
}
