all:
	cd apps && make
#cd examples && make

clean:
	cd apps && make clean
#cd examples && make clean

test:
	cd tests && make

.PHONY: all clean
