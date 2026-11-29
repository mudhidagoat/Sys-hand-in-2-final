# Kompiler indstillinger
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread \
           -Iinclude \
           -I/home/au802717/ecesyshat/Libraries/com \
           -I/home/au802717/ecesyshat/Libraries/SSD1306_OLED_RPI/include \
           -I/home/au802717/ecesyshat/Libraries/BMI160_SensorAPI

LDFLAGS = -pthread
LDLIBS = 

# Mapper og kildefiler (inkluderer nu også eksterne biblioteker)
SRC_DIR = src
OBJ_DIR = obj

SOURCES = $(wildcard $(SRC_DIR)/*.cpp) \
          $(wildcard /home/au802717/ecesyshat/Libraries/SSD1306_OLED_RPI/src/*.cpp) \
          $(wildcard /home/au802717/ecesyshat/Libraries/BMI160_SensorAPI/*.cpp)

# Generer objektfiler fra alle kildefiler
OBJECTS = $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(notdir $(SOURCES)))

TARGET = space_shooter

# Byg mål
all: $(OBJ_DIR) $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $(TARGET)

# Generisk regel til at kompilere uanset hvor kildefilen ligger
$(OBJ_DIR)/%.o:
	# Finder kilde-sti automatisk
	SRC_FILE=$$(find /home/au802717/ecesyshat/Libraries $(SRC_DIR) -name "$*.cpp" | head -n 1); \
	$(CXX) $(CXXFLAGS) -c $$SRC_FILE -o $@

# Opret obj mappe
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Ryd op
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Kør spillet
run: $(TARGET)
	sudo ./$(TARGET)

.PHONY: all clean run