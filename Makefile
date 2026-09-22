CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

TARGET = AnbarDar

SRCS = src/main.cpp \
       src/IOHandle.cpp \
       src/Shipment.cpp \
       src/RegularShipment.cpp \
       src/OrganicShipment.cpp \
       src/GreenhouseShipment.cpp \
       src/Bin.cpp \
       src/StandardBin.cpp \
       src/ColdBin.cpp \
       src/DedicatedBin.cpp \
       src/Warehouse.cpp

OBJS = $(SRCS:.cpp=.o)

ifeq ($(OS),Windows_NT)
    RM = del /Q /F
    FIX_PATH = $(subst /,\,$1)
else
    RM = rm -f
    FIX_PATH = $1
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	-$(RM) $(call FIX_PATH,$(OBJS)) $(TARGET).exe 2>nul

.PHONY: all clean