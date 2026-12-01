CXX      := g++
CXXFLAGS := -Wall -Wextra -std=c++17 -Ilibs/raylib/include
RAYLIB   := libs/raylib/lib/libraylib.a
LDLIBS   := -lGL -lm -lpthread -ldl -lrt -lX11

SRC_DIR  := src
OUT_DIR  := game

TARGET   := $(OUT_DIR)/jogo
SRCS     := $(wildcard $(SRC_DIR)/*.cpp)


$(TARGET): $(SRCS) | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@ $(RAYLIB) $(LDLIBS)


run: $(TARGET)
	./$(TARGET)


$(OUT_DIR):
	mkdir -p $@


clean:
	rm -rf $(OUT_DIR)

.PHONY: run
