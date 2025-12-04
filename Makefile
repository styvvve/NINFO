# Nom de l'exécutable
TARGET = snake-menu

# Compilateur
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.

# Fichiers sources
SRC = main.cpp \
      game/C_game.cpp \
      game/play/C_startgame.cpp \
      game/setting/C_setting.cpp

# Fichiers objets
OBJ = $(SRC:.cpp=.o)

# Librairies SFML
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

# Règle principale
all: $(TARGET)

# Link final
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

# Compilation des .cpp → .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f $(OBJ) $(TARGET)

# Exécuter l'app
run: all
	./$(TARGET)
