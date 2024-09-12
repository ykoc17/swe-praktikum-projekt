<<<<<<< HEAD
all: examples
	cd examples && make 

# test:
# 	cd apps && make test

# depend:
# 	cd apps && make depend

# doc:
# 	tree lib apps > tree.out
# 	doxygen
=======
all:
	cd apps && make
#cd examples && make
>>>>>>> base_structure

clean:
	cd apps && make clean
#cd examples && make clean

.PHONY: all clean
