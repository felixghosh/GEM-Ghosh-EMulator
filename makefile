FLAGS = -std=c23 -Wall -Wextra -pedantic $(DEBUG_FLAGS) $(OPTIMIZATION_FLAGS)
DEBUG_FLAGS = -g -DGCL_DEBUG -fanalyzer -Wshadow -Wconversion -Wdouble-promotion -Wundef -fsanitize=address,undefined
OPTIMIZATION_FLAGS = 
GEM_OBJECTS = obj/gem.o obj/util.o obj/decode.o
CC = gcc-14
LIBS = -lgcl
INCLUDES = -I include

debug: $(GEM_OBJECTS) $(LIBS)
	$(CC) $(FLAGS) $(INCLUDES) $(GEM_OBJECTS) $(LIBS) -o gem

release: DEBUG_FLAGS = 
release: OPTIMIZATION_FLAGS = -O3
release: $(GEM_OBJECTS) $(LIBS) 
	$(CC) $(FLAGS) $(INCLUDES) $(GEM_OBJECTS) $(LIBS) -o gem
	sudo cp gem /usr/bin/gem

test: debug compile_test
	./test/test_gem

compile_test:
	$(CC) $(FLAGS) $(INCLUDES) $(LIBS) test/test_gem.c -o test/test_gem

test_legacy: debug
	./gem test/test_programs/legacy_and_others/bin/test1.bin

clear:
	rm gem $(GEM_OBJECTS)

clean: clear release

obj/gem.o: src/gem.c include/gem.h
	$(CC) -c $(FLAGS) $(INCLUDES) src/gem.c -o obj/gem.o

obj/util.o: src/util.c include/util.h
	$(CC) -c $(FLAGS) $(INCLUDES) src/util.c -o obj/util.o

obj/decode.o: src/decode.c include/decode.h
	$(CC) -c $(FLAGS) $(INCLUDES) src/decode.c -o obj/decode.o
