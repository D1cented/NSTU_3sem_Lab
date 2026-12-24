CXX ?= g++
CPPFLAGS := -Icpp/include -Ithird_party
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
COVFLAGS := -std=c++17 -O0 -g --coverage -Wall -Wextra -Wpedantic

LIB_SOURCES := $(wildcard cpp/src/*.cpp)
LIB_OBJECTS := $(patsubst cpp/src/%.cpp,build/src/%.o,$(LIB_SOURCES))
TEST_SOURCES := $(wildcard cpp/tests/*.cpp)
TEST_OBJECTS := $(patsubst cpp/tests/%.cpp,build/tests/%.o,$(TEST_SOURCES))
APP_OBJECT := build/app/main.o
BENCH_OBJECT := build/benchmarks/benchmarks.o
COV_LIB_OBJECTS := $(patsubst cpp/src/%.cpp,build/cov_src/%.o,$(LIB_SOURCES))
COV_TEST_OBJECTS := $(patsubst cpp/tests/%.cpp,build/cov_tests/%.o,$(TEST_SOURCES))
GO_SOURCES := $(shell find go -type f -name '*.go')
DEPS := $(LIB_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d) $(APP_OBJECT:.o=.d) $(BENCH_OBJECT:.o=.d) $(COV_LIB_OBJECTS:.o=.d) $(COV_TEST_OBJECTS:.o=.d)

.PHONY: all cpp go test test-cpp test-go coverage coverage-cpp coverage-go benchmark sanitize lint lint-cpp lint-go demo clean

all: cpp go

cpp: bin/lr3_cpp

go: bin/lr3_go

bin/lr3_cpp: $(APP_OBJECT) $(LIB_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

bin/lr3_go: $(GO_SOURCES) go/go.mod
	@mkdir -p $(@D)
	cd go && go build -o ../bin/lr3_go ./cmd

bin/cpp_tests: $(TEST_OBJECTS) $(LIB_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

bin/cpp_benchmarks: $(BENCH_OBJECT) $(LIB_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

bin/cpp_tests_cov: $(COV_TEST_OBJECTS) $(COV_LIB_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(COVFLAGS) $^ -o $@

build/src/%.o: cpp/src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build/tests/%.o: cpp/tests/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build/app/%.o: cpp/app/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build/benchmarks/%.o: cpp/benchmarks/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build/cov_src/%.o: cpp/src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(COVFLAGS) -MMD -MP -c $< -o $@

build/cov_tests/%.o: cpp/tests/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: test-cpp test-go

test-cpp: bin/cpp_tests
	./bin/cpp_tests

test-go:
	cd go && go test ./...

coverage: coverage-cpp coverage-go

coverage-cpp: bin/cpp_tests_cov
	rm -f build/cov_src/*.gcda
	./bin/cpp_tests_cov
	@mkdir -p docs/coverage
	gcovr --root . --filter 'cpp/(include|src)/' --html --html-title 'LR3 C++ coverage' -o docs/coverage/cpp_coverage.html
	gcovr --root . --filter 'cpp/(include|src)/' --txt -o docs/coverage/cpp_coverage.txt

coverage-go:
	@mkdir -p build docs/coverage
	cd go && go test ./... -coverprofile=../build/go_coverage.out
	cd go && go tool cover -html=../build/go_coverage.out -o ../docs/coverage/go_coverage.html
	cd go && go tool cover -func=../build/go_coverage.out | tee ../docs/coverage/go_coverage.txt

benchmark: bin/cpp_benchmarks
	@mkdir -p docs
	{ ./bin/cpp_benchmarks; cd go && go test ./internal/structures -run='^$$' -bench=. -benchtime=100ms; } 2>&1 | tee docs/benchmark_results.txt

sanitize:
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer cpp/src/*.cpp cpp/tests/*.cpp -o bin/cpp_tests_san
	ASAN_OPTIONS=detect_leaks=1 ./bin/cpp_tests_san

lint: lint-cpp lint-go

lint-cpp:
	clang-tidy cpp/src/*.cpp cpp/app/main.cpp -- $(CPPFLAGS) $(CXXFLAGS)

lint-go:
	cd go && go vet ./...
	cd go && test -z "$$(gofmt -l .)"

demo: cpp go
	./bin/lr3_cpp demo data/cpp_demo.bin
	./bin/lr3_go demo data/go_demo.txt

clean:
	rm -rf build bin
	rm -f docs/coverage/*.html docs/coverage/*.txt docs/benchmark_results.txt

-include $(DEPS)
