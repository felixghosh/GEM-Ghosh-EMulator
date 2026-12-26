FLAGS = -Wall -Wextra -pedantic $(DEBUG_FLAGS) $(OPTIMIZATION_FLAGS)
DEBUG_FLAGS = -g -DGCL_DEBUG -fanalyzer -Wshadow -Wconversion -Wdouble-promotion -Wundef -fsanitize=address,undefined
OPTIMIZATION_FLAGS = 
GEM_OBJECTS = obj/gem.o
CC = gcc
LIBS = -lgcl
INCLUDES = -I include

debug: $(GEM_OBJECTS) $(LIBS)
	$(CC) $(FLAGS) $(INCLUDES) $(GEM_OBJECTS) $(LIBS) -o gem

release: DEBUG_FLAGS = 
release: OPTIMIZATION_FLAGS = -O3
release: $(GEM_OBJECTS) $(LIBS) 
	$(CC) $(FLAGS) $(INCLUDES) $(GEM_OBJECTS) $(LIBS) -o gem

test: debug
	./gem ../GAS-Ghosh_ASsembler/out.bin

clear:
	rm a.out $(GEM_OBJECTS)

clean: clear main

obj/gem.o: src/gem.c include/gem.h
	$(CC) -c $(FLAGS) $(INCLUDES) src/gem.c -o obj/gem.o
