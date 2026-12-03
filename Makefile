SRC_DIR      := src
OUT_DIR      := game
SRCS         := $(wildcard $(SRC_DIR)/*.cpp)
CXXFLAGS     := -Wall -Wextra -std=c++17 -Ilibs/raylib/include

# Alvos
TARGET_LINUX := $(OUT_DIR)/jogo
TARGET_WIN   := $(OUT_DIR)/jogo.exe

# Configurações Linux
CXX_LINUX    := g++
RAYLIB_LINUX := libs/raylib/lib/libraylib.a
LDLIBS_LINUX := -lGL -lm -lpthread -ldl -lrt -lX11

# Configurações Windows (Cross-compilation)
CXX_WIN      := x86_64-w64-mingw32-g++
RAYLIB_WIN   := libs/raylib/lib-win/libraylib.a
LDFLAGS_WIN  := -static
LDLIBS_WIN   := -lopengl32 -lgdi32 -lwinmm

# Regra padrão: compila as duas versões ao rodar apenas 'make'
all: $(TARGET_LINUX) $(TARGET_WIN)

# Compila a versão Linux
$(TARGET_LINUX): $(SRCS) | $(OUT_DIR)
	$(CXX_LINUX) $(CXXFLAGS) $(SRCS) -o $@ $(RAYLIB_LINUX) $(LDLIBS_LINUX)

# Compila a versão Windows
$(TARGET_WIN): $(SRCS) | $(OUT_DIR)
	$(CXX_WIN) $(CXXFLAGS) $(SRCS) -o $@ $(LDFLAGS_WIN) $(RAYLIB_WIN) $(LDLIBS_WIN)

# Executa a versão Linux localmente
run: $(TARGET_LINUX)
	./$(TARGET_LINUX)

$(OUT_DIR):
	mkdir -p $@

clean:
	rm -rf $(OUT_DIR)

.PHONY: all run clean