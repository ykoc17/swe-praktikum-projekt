BASE_DIR=/media/sf_swe-praktikum-projekt
#CPPC=g++-11 -std=c++20 -Wall -Wextra -pedantic -O3 
CPPC=g++-11 -std=c++20 -O3
INC=-I$(BASE_DIR) -I./
THIRDPARTY_INC=-I$(BASE_DIR)/thirdParty/ad/ -I$(BASE_DIR)/thirdParty/eigen-3.4.0/ -I$(BASE_DIR)/thirdParty/Smoothing_Essential/inc/ -I/usr/local/include -L/usr/local/lib -lgtest -lgtest_main -pthread

main.exe : main.o
	$(CPPC) $< -o$@

main.o : test_adam.cpp 
	$(CPPC) -c $(INC) $(THIRDPARTY_INC) $< -o$@

clean:
	rm -f *.o *.exe *.plt Makefile.bak *.out

.PHONY: clean 