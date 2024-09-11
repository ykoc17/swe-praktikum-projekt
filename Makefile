all: examples
	cd examples && make 

# test:
# 	cd apps && make test

# depend:
# 	cd apps && make depend

# doc:
# 	tree lib apps > tree.out
# 	doxygen

clean:
	cd apps && make clean
	cd examples_smooth && make clean
	rm -fr html tree.out

.PHONY: all test depend doc clean
