# --- Compiler and settings ---
CC = gcc
CFLAGS = -O2 -Wall -std=c99
LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm
INCLUDE = -I/mingw64/include
LIBPATH = -L/mingw64/lib

# --- Project setup ---
SRC = main.c
OUT = main.exe
ASSETS_DIR = assets
BUILD_DIR = build

# --- Default target ---
all: $(OUT)

$(OUT): $(SRC)
	@echo Compiling $(SRC)...
	$(CC) $(SRC) -o $(OUT) $(CFLAGS) $(INCLUDE) $(LIBPATH) $(LDFLAGS)
	@echo Build complete: $(OUT)

# --- Run game ---
run: $(OUT)
	@echo Running game...
	./$(OUT)

# --- Copy assets to build folder (optional) ---
copy-assets:
	@mkdir -p $(BUILD_DIR)
	@cp -r $(ASSETS_DIR) $(BUILD_DIR)/

# --- Clean compiled files ---
clean:
	@echo Cleaning project...
	@rm -f $(OUT)
	@rm -rf $(BUILD_DIR)
	@echo Done.
