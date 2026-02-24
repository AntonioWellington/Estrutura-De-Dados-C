# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -fPIC \
        -Ilists/include \
        -Itypes/include
LDFLAGS = -shared

# Targets
TARGET_LIB = datastructureslib.dll
TARGET_EXE = programa.exe

# Subpastas com Makefiles
MODULES = lists types

# Objs: todos os .o gerados nas builds de cada módulo
OBJS = $(wildcard build/*/*.o)

.PHONY: all objs lib exe clean

# Target principal
all: lib exe

# Gera todos os .o chamando os Makefiles de cada módulo
objs:
	@echo "Compilando módulos..."
	@for %%d in ($(MODULES)) do $(MAKE) -C %%d

# Cria a DLL juntando todos os .o
datastructureslib.dll: $(OBJS)
	gcc -shared -o datastructureslib.dll $(OBJS) -Wl,--out-implib,datastructureslib.a


# Compila o executável main.c usando a DLL
exe: lib
	@echo "Compilando executável $(TARGET_EXE)..."
	$(CC) main.c -Ilists/include -Itypes/include -L. -ldatastructureslib -o $(TARGET_EXE)

# Limpar arquivos gerados
clean:
	@echo "Limpando arquivos..."
	if exist $(TARGET_LIB) del /Q $(TARGET_LIB)
	if exist $(TARGET_EXE) del /Q $(TARGET_EXE)
	if exist types\build\*.o del /Q types\build\*.o
	for %%d in (lists) do if exist %%d\* del /Q %%d\*\build\*.o
