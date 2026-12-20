package main

import "fmt"
import "net/http"

func colors(w http.ResponseWriter, req *http.Request) {
    fmt.Fprintf(w, "colors\n");
}

func main() {
    http.HandleFunc("/colors", colors);
    http.ListenAndServe(":8080", nil);
}
