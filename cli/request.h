#ifndef _REQUEST_H
#define _REQUEST_H

#include <string.h>
#include <stdlib.h>

struct raw_data {
    char *data;
    size_t sz;
};

size_t process_response(char *data, size_t size, size_t nmemb, void *userp);
int make_get_request(struct raw_data *raw);

#endif
