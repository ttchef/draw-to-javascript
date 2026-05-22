
CC =

CFLAGS = -o3
LDFLAGS =

EXE_NAME =

OS ?= linux
ifeq ($(OS),linux)
	CC := gcc
	CFLAGS +=
	LDFLAGS := -lraylib -lm
	EXE_NAME := main
else
	CC := x86_64-w64-mingw32-gcc
	CFLAGS += -Iraylib/include -Ilibtinyfiledialogs
	LDFLAGS := -L./raylib/lib -l:libraylib.a -lwinmm -lgdi32 -lopengl32 -luser32 -lkernel32 -lcomdlg32 -lole32
	EXE_NAME := main.exe
	WINDOWS_SOURCES = libtinyfiledialogs/tinyfiledialogs.c
endif

all:
	$(CC) $(CFLAGS) main.c darray.c arena_allocator.c portal_file_dialog.c $(WINDOWS_SOURCES) -o $(EXE_NAME) $(LDFLAGS)

clean:
	rm -rf main main.exe
