CC_MAC      := clang
CFLAGS      := -O2 -g -Wall -Wextra -fno-omit-frame-pointer -finstrument-functions
LDFLAGS_MAC := -Wl,-no_pie

CC_WIN      := x86_64-w64-mingw32-gcc
CFLAGS_WIN  := -O2 -g -Wall -Wextra -finstrument-functions
LDFLAGS_WIN :=

SRC := src/main.c src/profiler.c
INC := -Iinclude

all: mac win

mac: build/mac/app
win: build/win/app.exe

build/mac/app: $(SRC)
	@mkdir -p build/mac
	$(CC_MAC) $(CFLAGS) $(INC) -o $@ $(SRC) $(LDFLAGS_MAC)

build/win/app.exe: $(SRC)
	@mkdir -p build/win
	$(CC_WIN) $(CFLAGS_WIN) $(INC) -o $@ $(SRC) $(LDFLAGS_WIN)

clean:
	rm -rf build profile*.raw profile*.csv compare.csv