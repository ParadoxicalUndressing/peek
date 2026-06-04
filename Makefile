all: clean checkstyle compile test_compile test

compile:
	gcc -Ilib -o peek src/main.c src/color.c lib/tomlc17.c
test_compile:
	gcc -Ilib -Isrc -o test_runner src/color.c tests/color_test.c -lcriterion
test: test_compile
	./test_runner --verbose
checkstyle:
	clang-format-18 --dry-run -Werror src/*.c tests/*.c
clean:
	rm -f a.out peek
install: compile
	mkdir -p ~/.config
	cp peek /usr/local/bin/peek
	cp peek.toml ~/.config/peek.toml
