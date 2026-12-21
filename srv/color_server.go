package main

import (
    "fmt"
    "net/http"
    "encoding/json"
    "os"
    "log"
)

// Colors

type RgbSpace struct {
    R, G, B uint8
}

type Color struct {
    Name        string
    Hex         string
    Rgb         RgbSpace
    Category    string
}

type ColorArray []Color

type ColorSet struct {
    Colors ColorArray
}

// Errors

const (
    ErrFileNotFound = "Server Error: Failed to load color set"
    ErrMalformedData = "Server Error: Malformed data set"
)

// Functions

func openColorFile(name string) *os.File {
    file, err := os.Open(name)
    if err != nil {
        log.Println(err)
        return nil
    }
    return file
}

func decodeJsonFile(file *os.File) (ColorSet, error) {
    var cs ColorSet
    dec := json.NewDecoder(file)
    if err := dec.Decode(&cs); err != nil {
        log.Println(err)
        return ColorSet{}, err
    }
    return cs, nil
}

func colorSetToBytes(cs ColorSet) ([]byte, error) {
    raw, err := json.Marshal(&cs)
    if err != nil {
        log.Println(err)
        return nil, err
    }
    return raw, nil
}

func colors(w http.ResponseWriter, req *http.Request) {
    file := openColorFile("colors.json")
    if file == nil { 
        w.Write([]byte(ErrFileNotFound))
        return
    }
    defer file.Close()

    cs, err := decodeJsonFile(file)
    if err != nil {
        w.Write([]byte(ErrMalformedData))
        return
    }

    raw, err := colorSetToBytes(cs)
    if err != nil {
        w.Write([]byte(ErrMalformedData))
        return
    }

    w.Write(raw)

    fmt.Println("Sent:\n", string(raw))
}

func main() {
    fmt.Println("Color set server is running...")

    http.HandleFunc("/colors", colors);
    http.ListenAndServe(":8080", nil);
}
