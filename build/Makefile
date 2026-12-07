CXX        := g++
PKG_CFLAGS := $(shell pkg-config --cflags sdl2 libpng vorbisfile)
PKG_LIBS   := $(shell pkg-config --libs sdl2 libpng vorbisfile)
CXXFLAGS   := -std=c++20 -fwrapv -O1 -g -I../runtime -I../gen $(PKG_CFLAGS) -MMD -MP
LDFLAGS    := $(PKG_LIBS) -lpthread

GEN_SRCS   := $(sort $(wildcard ../gen/*.cpp))
RT_SRCS    := $(filter-out ../runtime/plat_3ds.cpp,$(sort $(wildcard ../runtime/*.cpp)))

GEN_OBJS   := $(patsubst ../gen/%.cpp,obj/%.o,$(GEN_SRCS))
RT_OBJS    := $(patsubst ../runtime/%.cpp,obj/%.o,$(RT_SRCS))
OBJS       := $(GEN_OBJS) $(RT_OBJS) obj/cn_glyphs.o
DEPS       := $(OBJS:.o=.d)

TARGET     := ladxhd-host

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

obj/%.o: ../gen/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

obj/%.o: ../runtime/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

obj/cn_glyphs.o: ../runtime/cn_glyphs.S ../fonts/ladx-glyphs.bin
	@mkdir -p $(dir $@)
	$(CXX) -DCN_GLYPHS_FILE='"../fonts/ladx-glyphs.bin"' -c $< -o $@

clean:
	rm -rf obj $(TARGET)

-include $(DEPS)
