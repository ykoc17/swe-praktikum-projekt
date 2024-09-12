INCLUDEPATH=../thirdParty/Smoothing_Essential/inc/

all: functions.exe function_plotting.exe

functions.exe : functions.cpp
	g++-10 -std=c++20 -I$(INCLUDEPATH) functions.cpp -o functions.exe
# 
function_plotting.exe : function_plotting.cpp
	g++-10 -std=c++20 -I$(INCLUDEPATH) function_plotting.cpp -o function_plotting.exe




clean: 
	rm *.o *.exe

.PHONY: clean