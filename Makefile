CXX = g++

LIB = lib
SRC = src
BUILD = build
BIN = bin
IMGUI = $(LIB)/imgui
BUILD_IMGUI = $(BUILD)/imgui

LINK = -lglfw3 -lglm -lassimp -lz
INCLUDE = -Iinclude -Iinclude/imgui

FLAGS = -std=c++20

TARGET = $(BIN)/out

LIB_OBJ = $(patsubst $(LIB)/%.c, $(BUILD)/%.o, $(shell find $(LIB) -name '*.c')) $(patsubst $(LIB)/%.cpp, $(BUILD)/%.o, $(shell find $(LIB) -name '*.cpp'))

SRC_OBJ = $(patsubst $(SRC)/%.cpp, $(BUILD)/%.o, $(shell find $(SRC) -name '*.cpp'))


all: $(TARGET)

$(TARGET): $(LIB_OBJ) $(SRC_OBJ) | bin
	$(CXX) $(FLAGS) $(INCLUDE) -L$(LIB) $^ $(LINK) -o $@

$(BUILD)/%.o: $(LIB)/%.c | build
	$(CXX) $(FLAGS) $(INCLUDE) -c $< -o $@

$(BUILD)/%.o: $(LIB)/%.cpp | build
	$(CXX) $(FLAGS) $(INCLUDE) -c $< -o $@


$(BUILD)/%.o: $(SRC)/%.cpp | build
	$(CXX) $(FLAGS) $(INCLUDE) -c $< -o $@

build:
	mkdir -p $(BUILD)
	mkdir -p $(BUILD_IMGUI)


bin: 
	mkdir -p $(BIN)

clean:
	rm -rf $(BUILD)
	rm -rf $(BIN)
