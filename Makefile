CXX = g++
CXXFLAGS = -Wall -std=c++11 -MMD -MP
LDFLAGS = -lGL -lGLU -lglut

BUILD_DIR = build
SOURCES = $(wildcard *.cpp)
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
DEPENDS = $(OBJECTS:.o=.d)
TARGET = paint_app

# Regla principal
all: $(TARGET)

# Linkear el ejecutable
$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $^ $(LDFLAGS)
	@echo "✓ Compilación completada"

# Compilar cada archivo .cpp a .o
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "  Compilado: $<"

# Incluir archivos de dependencia
-include $(DEPENDS)

# Limpiar
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
	@echo "✓ Limpieza completada"

# Ejecutar
run: $(TARGET)
	./$(TARGET)

# Ejecutar con limpieza previa
fresh: clean all

.PHONY: all clean run fresh
