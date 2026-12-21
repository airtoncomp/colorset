## ColorSet

A toy application of a client developed in C/Raylib that
connect to a server coded in Go. The client makes GET request
to the server of color set and plot the colors on screen.

Developed just for experimentation.

![ColorSet Toy](images/colorset_toy.png)

## Run

Start server:

```
cd srv/
go run color_server.go
```

Start client:

```
cd cli/
make
./colorset_cli
```

## Dependencies

- Libcurl
- Raylib
- MyJSON: https://github.com/airtoncomp/myjson

