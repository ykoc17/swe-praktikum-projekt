INCLUDEPATH=../thirdParty/Smoothing_Essential/inc/ -I../src/ -I../thirdParty/eigen3/
#-I/usr/local/include/eigen3/

all: functions.exe function_plotting.exe

functions.exe : functions.cpp
	g++-11 -std=c++20 -I$(INCLUDEPATH) functions.cpp -o functions.exe
# 
function_plotting.exe : function_plotting.cpp
	g++-11 -std=c++20 -I$(INCLUDEPATH) function_plotting.cpp -o function_plotting.exe

new_example.exe : new_example.cpp
	g++-11 -std=c++20 -I$(INCLUDEPATH) new_example.cpp -o new_example.exe




clean: 
	rm *.exe

.PHONY: clean