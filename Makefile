# ==========================================
# 1. Arquivos e Flags Comuns
# ==========================================
SRC_DIR  := src
OUT_DIR  := game

SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
HDRS     := $(wildcard $(SRC_DIR)/*.hpp)
CXXFLAGS := -Wall -Wextra -std=c++17 -Ilibs/raylib/include

# ==========================================
# 2. Configuração das Plataformas
# ==========================================
TARGET_LINUX := $(OUT_DIR)/jogo
CXX_LINUX    := g++
LIBS_LINUX   := libs/raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

TARGET_WIN   := $(OUT_DIR)/jogo.exe
CXX_WIN      := x86_64-w64-mingw32-g++
LIBS_WIN     := -static libs/raylib/lib-win/libraylib.a -lopengl32 -lgdi32 -lwinmm

# ==========================================
# 3. Comandos do Terminal
# ==========================================
.PHONY: all linux win run clean

all: linux win

linux: $(TARGET_LINUX)
win:   $(TARGET_WIN)

run: $(TARGET_LINUX)
	./$(TARGET_LINUX)

clean:
	rm -rf $(OUT_DIR)

# ==========================================
# 4. Regras de Compilação
# ==========================================
$(TARGET_LINUX): $(SRCS) $(HDRS) | $(OUT_DIR)
	$(CXX_LINUX) $(CXXFLAGS) $(SRCS) -o $@ $(LIBS_LINUX)

$(TARGET_WIN): $(SRCS) $(HDRS) | $(OUT_DIR)
	$(CXX_WIN) $(CXXFLAGS) $(SRCS) -o $@ $(LIBS_WIN)

$(OUT_DIR):
	mkdir -p $@