all:
	cd apps && make
	cd examples && make

clean:
	cd apps && make clean
	cd examples && make clean

.PHONY: all clean
