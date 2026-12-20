package main

import (
    "fmt"
    "net/http"
    "encoding/json"
    "os"
    "log"
)

// Colors

type RgbNotation struct {
    R, G, B int
}

type Color struct {
    Name        string
    Hex         string
    Rgb         RgbNotation
    Category    string
}

type ColorArray []Color

type ColorSet struct {
    Colors ColorArray
}

// Errors

const (
    ErrFileNotFound = iota
)

func errToStr(m map[int]string, err int) string {
    return m[err]
}

// Functions

func openColorFile(name string) *os.File {
    file, err := os.Open(name)
    if err != nil {
        log.Println(err)
        return nil
    }
    return file
}

func colors(w http.ResponseWriter, req *http.Request) {
    file := openColorFile("colors.json")
    if file != nil { defer file.Close() }

    //TODO: decode json
    dec := json.NewDecoder(file)
    //t, err := dec.Token()
    //if err != nil {
    //    log.Println(err)
    //}
    //fmt.Printf("%T: %v\n", t, t)

    var cs ColorSet
    err := dec.Decode(&cs)
    if (err != nil) {
        log.Println(err)
    }
    fmt.Printf("%T", cs)
}

func createErrorMap() map[int]string {
    m := make(map[int]string)
    m[ErrFileNotFound] = "Server Error: Failed to load color set"
    return m
}

func main() {
    //m := createErrorMap()
    //fmt.Println(errToStr(m, ErrFileNotFound))

    http.HandleFunc("/colors", colors);
    http.ListenAndServe(":8080", nil);
}
