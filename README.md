## ColorSet

A toy application of a client developed in C/Raylib that
connect to a server coded in Go. The client makes GET request
to the server of color set and plot the colors on screen.

Developed just for experimentation.

![ColorSet Toy](colorset_toy.png)

## Run

Start server:

- The server listen on localhost and serves color set as JSON data.

```
cd srv/
go run color_server.go
```

Start client:

- The client make GET request on localhost:8080/colors, parses JSON data
  draw shapes and texts on screen with colors.

- The color set is shown as set of 5 colors per time.

```
cd cli/
make
./colorset_cli
```

## Dependencies

- Libcurl
- Raylib
- MyJSON: https://github.com/airtoncomp/myjson

