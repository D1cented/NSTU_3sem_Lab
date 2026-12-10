CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Istructures -Itasks
CPPFLAGS := -MMD -MP

# Все .cpp из structures/ и tasks/ становятся общей библиотекой проекта.
LIB_SOURCES := $(wildcard structures/*.cpp) $(wildcard tasks/*.cpp)
LIB_OBJECTS := $(patsubst %.cpp,build/%.o,$(LIB_SOURCES))
MAIN_OBJECT := build/app/main.o
TEST_OBJECT := build/tests/unit_tests.o
DEPS := $(LIB_OBJECTS:.o=.d) $(MAIN_OBJECT:.o=.d) $(TEST_OBJECT:.o=.d)

.PHONY: all test benchmark report clean

all: bin/lr2

bin/lr2: $(MAIN_OBJECT) $(LIB_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

bin/tests: $(TEST_OBJECT) $(LIB_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Одно правило повторяет в build/ структуру каталогов исходников.
build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

test: bin/lr2 bin/tests
	./bin/tests
	python3 tests/cli_tests.py

benchmark: bin/lr2
	./bin/lr2 6 | tee docs/hash_results.txt

report: bin/lr2
	python3 tools/make_report.py

clean:
	rm -rf build bin

-include $(DEPS)
