# ============================================================
#  Matrix multi-file build
#  WARNING: recipe lines MUST start with a real TAB, not spaces
# ============================================================

CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET   = app.exe
OBJS     = main.o matrix.o

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# matrix.h as a dependency -> editing the header also triggers a rebuild
$ %.o: %.cpp 
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJS) $(TARGET)
