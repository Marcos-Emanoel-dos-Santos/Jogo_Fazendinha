# ==========================================
# 1. Diretórios e Flags Comuns
# ==========================================
SRC_DIR   := src
BUILD_DIR := build
OUT_DIR   := game

SRCS      := $(wildcard $(SRC_DIR)/*.cpp)
CXXFLAGS  := -Wall -Wextra -std=c++17 -Ilibs/raylib/include
DEPFLAGS  := -MMD -MP

# ==========================================
# 2. Configuração Linux
# ==========================================
TARGET_LINUX  := $(OUT_DIR)/jogo
OBJ_DIR_LINUX := $(BUILD_DIR)/linux
OBJS_LINUX    := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR_LINUX)/%.o,$(SRCS))
DEPS_LINUX    := $(OBJS_LINUX:.o=.d)

CXX_LINUX     := g++
LIBS_LINUX    := libs/raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

# ==========================================
# 3. Configuração Windows (Cross-compile)
# ==========================================
TARGET_WIN    := $(OUT_DIR)/jogo.exe
OBJ_DIR_WIN   := $(BUILD_DIR)/win
OBJS_WIN      := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR_WIN)/%.o,$(SRCS))
DEPS_WIN      := $(OBJS_WIN:.o=.d)

CXX_WIN       := x86_64-w64-mingw32-g++
CXXFLAGS_WIN := $(CXXFLAGS) -O2 -ffunction-sections -fdata-sections
LDFLAGS_WIN  := -static -s -Wl,--gc-sections
LIBS_WIN      := libs/raylib/lib-win/libraylib.a -lopengl32 -lgdi32 -lwinmm

# ==========================================
# 4. Comandos do Terminal
# ==========================================
.PHONY: all linux win run clean

all: linux win

linux: $(TARGET_LINUX)
win:   $(TARGET_WIN)

run: $(TARGET_LINUX)
	./$(TARGET_LINUX)

clean:
	rm -rf $(BUILD_DIR) $(OUT_DIR)

# ==========================================
# 5. Linkagem (.o -> Executável)
# ==========================================
$(TARGET_LINUX): $(OBJS_LINUX) | $(OUT_DIR)
	$(CXX_LINUX) $(OBJS_LINUX) -o $@ $(LIBS_LINUX)

$(TARGET_WIN): $(OBJS_WIN) | $(OUT_DIR)
	$(CXX_WIN) $(LDFLAGS_WIN) $(OBJS_WIN) -o $@ $(LIBS_WIN)

# ==========================================
# 6. Compilação Incremental (.cpp -> .o + .d)
# ==========================================
$(OBJ_DIR_LINUX)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR_LINUX)
	$(CXX_LINUX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(OBJ_DIR_WIN)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR_WIN)
	$(CXX_WIN) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# ==========================================
# 7. Pastas e Inclusão dos .d
# ==========================================
$(OUT_DIR) $(OBJ_DIR_LINUX) $(OBJ_DIR_WIN):
	mkdir -p $@

-include $(DEPS_LINUX) $(DEPS_WIN)