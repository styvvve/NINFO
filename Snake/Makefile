# Nom de l'exécutable
TARGET = snake-menu

# Compilateur
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.

# Fichiers sources
SRC = main.cpp \
      Jeu/C_game.cpp \
      Jeu/play/C_playgame.cpp \
      Jeu/setting/C_setting.cpp \
	  Outils/Score/Score.cpp \
	  Outils/Random/Random.cpp \
	  Outils/Timer/Timer.cpp

# Fichiers objets
OBJ = $(SRC:.cpp=.o)

# Librairies SFML
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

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
