CFLAGS := -std=c23 -Wall -Wextra -Wpedantic
CLIBS := -lcurl -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRCS := main.c request.c colors.c myjson/myjson.c

compile:
	gcc -g $(CFLAGS) $(SRCS) -o colorset_cli $(CLIBS)
