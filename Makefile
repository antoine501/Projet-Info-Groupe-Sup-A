Makefile
# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -g

# Nom de l'exécutable final
TARGET = programme

# Liste des fichiers source (.c)
# ⚠️ Remplacez "main.c" par le nom du fichier qui contient votre fonction main() si besoin
SRC = main.c annees.c avl.c csv.c ages.c crash.c
OBJ = $(SRC:.c=.o)

# Règle principale (par défaut)
all: $(TARGET)

# Édition de liens pour créer l'exécutable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

# Règle générique pour compiler les fichiers .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers objets et de l'exécutable
clean:
	rm -f $(OBJ) $(TARGET)

# Règle pour tout recompiler de zéro
rebuild: clean all
