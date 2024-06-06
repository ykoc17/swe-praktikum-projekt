# BASE_DIR=/media/sf_SWE/projekt
CPPC=g++ -std=c++20 -Wall -Wextra -pedantic -O3 
INC=-I../thirdParty/ad/
# THIRDPARTY_INC=-I$(BASE_DIR)/thirdParty/ad -I$(BASE_DIR)/thirdParty/eigen-3.4.0 

example.exe : example.o
	$(CPPC) $< -o$@

example.o : example.cpp 
	$(CPPC) -c $(INC) $(THIRDPARTY_INC) $< -o$@

# test : main.exe
# 	./$< 10 > main.out
# 	diff main.out refOutput/ref.out

# depend : 
# 	makedepend $(INC) main.cpp

clean:
	rm -f *.o *.exe *.plt Makefile.bak *.out

.PHONY: clean 
