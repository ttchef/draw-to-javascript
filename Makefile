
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
	PLATFORM_SOURCES = portal_file_dialog.c platform_dialog_linux.c platform_paths.c stb_image_impl.c stb_image_write_impl.c
else
	CC := x86_64-w64-mingw32-gcc
	CFLAGS += -Iraylib/include -Ilibtinyfiledialogs
	LDFLAGS := -L./raylib/lib -l:libraylib.a -lwinmm -lgdi32 -lopengl32 -luser32 -lkernel32 -lcomdlg32 -lole32
	EXE_NAME := main.exe
	PLATFORM_SOURCES = libtinyfiledialogs/tinyfiledialogs.c platform_dialog_win.c platform_paths.c
endif

all:
	$(CC) $(CFLAGS) main.c darray.c arena_allocator.c $(PLATFORM_SOURCES) -o $(EXE_NAME) $(LDFLAGS)

clean:
	rm -rf main main.exe
