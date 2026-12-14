GUI ?= ON
all:
	cmake -S . -B build -DBIBLIOTECA_GUI=$(GUI)
	cmake --build build
roda: all
	./build/terminal
verifica: all
	./build/terminal | tail -n 1 | grep -x "vivos=0"
limpa:
	rm -rf build
