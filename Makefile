# =========================================================================
# CONFIGURACIÓN DE RUTAS Y COMPILACIÓN
# =========================================================================

CC = g++
# -I./include: Indica al compilador buscar las cabeceras (.h) en la carpeta include
CFLAGS = -Wall -Wextra -g3 -I./include
LDFLAGS = -lm
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

# ATENCIÓN: La carpeta data/ está dentro de src/
DATA_DIR_SRC = $(SRC_DIR)/data 

# Archivos objeto de la parte de LETRAS (compartidos por los ejecutables de Letras)
LETRAS_TDA_OBJS = $(OBJ_DIR)/Dictionary.o $(OBJ_DIR)/LettersSet.o $(OBJ_DIR)/LetterBag.o

# Archivos objeto de los programas ejecutables (contienen la función main)
# Se añade $(OBJ_DIR)/cifras.o
PROG_OBJS = $(OBJ_DIR)/testdiccionario.o $(OBJ_DIR)/cantidad_letras.o $(OBJ_DIR)/letras.o $(OBJ_DIR)/cifras.o

# Lista de todos los ejecutables finales
# Se añade $(BIN_DIR)/cifras
EXECS = $(BIN_DIR)/testdiccionario $(BIN_DIR)/cantidad_letras $(BIN_DIR)/letras $(BIN_DIR)/cifras

# =========================================================================
# REGLAS PRINCIPALES
# =========================================================================

# Regla por defecto: construye todos los ejecutables
all: dirs $(EXECS)

# Regla para asegurar que las carpetas de salida existen
dirs:
	mkdir -p $(BIN_DIR) $(OBJ_DIR)

# -------------------------------------------------------------------------
# 1. COMPILACIÓN DE ARCHIVOS OBJETO (.o)
# -------------------------------------------------------------------------

# Regla genérica: Compila .cpp de src a .o en obj.
# Esta regla compilará:
# - Los 3 .cpp de las clases TDA (Letras)
# - Los 4 .cpp de los programas principales (incluyendo cifras.cpp)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp 
	$(CC) $(CFLAGS) -c $< -o $@

# Regla para asegurar que todos los TDA .o se compilen
$(PROG_OBJS): $(LETRAS_TDA_OBJS)

# -------------------------------------------------------------------------
# 2. ENLAZADO DE EJECUTABLES
# -------------------------------------------------------------------------

# Regla para el ejecutable testdiccionario (LETRAS)
$(BIN_DIR)/testdiccionario: $(OBJ_DIR)/testdiccionario.o $(OBJ_DIR)/Dictionary.o
	$(CC) $^ -o $@

# Regla para el ejecutable cantidad_letras (LETRAS)
$(BIN_DIR)/cantidad_letras: $(OBJ_DIR)/cantidad_letras.o $(LETRAS_TDA_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@

# Regla para el ejecutable letras (LETRAS)
$(BIN_DIR)/letras: $(OBJ_DIR)/letras.o $(LETRAS_TDA_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@

# Regla para el ejecutable cifras (CIFRAS)
# Este programa solo requiere su propio .o y la biblioteca matemática.
$(BIN_DIR)/cifras: $(OBJ_DIR)/cifras.o
	$(CC) $(OBJ_DIR)/cifras.o $(LDFLAGS) -o $@

# =========================================================================
# COMANDOS ADICIONALES
# =========================================================================

# Limpiar archivos objeto y ejecutables
clean:
	rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/*

# Regla para la entrega
tgz: clean
	# Incluye include/, src/ (que contiene data/) y Makefile
	tar zcvf cifrasyletras.tgz include/ src/ Makefile