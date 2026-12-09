CXX = g++
AR = ar
CPPFLAGS =
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -MMD -MP
SQLITE_LIBS = -lsqlite3

TARGET = tictactoe
OBJ = main.o Listener.o Renderer.o Computer.o

TEST_TARGET = tests/run_tests
TEST_OBJ = tests/test_main.o tests/test_engine.o tests/test_storage.o

all: $(TARGET)

$(TARGET): $(OBJ) libengine.a libstorage.a
	$(CXX) $(OBJ) -L. -lstorage -lengine $(SQLITE_LIBS) -o $(TARGET)

libengine.a: GameEngine.o
	$(AR) rcs $@ $^

libstorage.a: Storage.o
	$(AR) rcs $@ $^

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST_TARGET): $(TEST_OBJ) libengine.a libstorage.a
	$(CXX) $(TEST_OBJ) -L. -lstorage -lengine $(SQLITE_LIBS) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

docs:
	doxygen Doxyfile

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o *.d *.a $(TARGET) tests/*.o tests/*.d $(TEST_TARGET) test_tictactoe.db

-include $(wildcard *.d tests/*.d)

.PHONY: all run test docs clean
