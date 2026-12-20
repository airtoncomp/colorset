package main

import (
    "fmt"
    "net/http"
//    "bufio"
//    "io"
    "os"
    "path/filepath"
    "log"
//    "maps"
)

const (
    ErrFileNotFound = iota
)

func errToStr(m map[int]string, err int) {
    fmt.Println("map: ", m[err])
}

func colors(w http.ResponseWriter, req *http.Request) {
    path := filepath.Join(os.TempDir(), "colors.json")
    colors, err := os.ReadFile(path)
    if err == nil {
        log.Println("Failed to read colors.json")
    }
    fmt.Println(colors);
}

func createErrorMap() map[int]string {
    m := make(map[int]string)
    m[ErrFileNotFound] = "Server Error: Failed to load color set"
    return m
}

func main() {
    m := createErrorMap()
    errToStr(m, ErrFileNotFound)

    http.HandleFunc("/colors", colors);
    http.ListenAndServe(":8080", nil);
}
