SHELL := /bin/bash
BUILD ?= build
INPUTS ?= $(BUILD)/inputs
CORE := $(INPUTS)/core
LUA := $(INPUTS)/lua/src
SQLITE := $(INPUTS)/sqlite
CORE_SOURCES := $(wildcard $(CORE)/*.cpp)
LUA_SOURCES := $(filter-out $(addprefix $(LUA)/,lua.c luac.c linit.c onelua.c),$(wildcard $(LUA)/*.c))
NATIVE_SOURCES := $(wildcard native/*.cpp)

.PHONY: all inputs core check
all: $(BUILD)/duel-fixture
inputs:
	./tools/fetch-inputs.sh "$(INPUTS)"

core: $(BUILD)/libocgcore.so

$(BUILD):
	mkdir -p "$@"

$(BUILD)/libocgcore.so: $(CORE_SOURCES) $(LUA_SOURCES) $(wildcard $(CORE)/*.h $(LUA)/*.h) upstream.lock Makefile | $(BUILD)
	test -f "$(CORE)/ocgapi.h" -a -f "$(LUA)/lua.h"
	$(CXX) -std=c++14 -O2 -fPIC -shared -fvisibility=hidden -DLUA_USE_LINUX -I "$(LUA)" \
		-o "$@" $(CORE_SOURCES) -x c++ $(LUA_SOURCES) -x none -ldl -lm

$(BUILD)/sqlite.o: $(SQLITE)/sqlite3.c $(SQLITE)/sqlite3.h upstream.lock Makefile | $(BUILD)
	$(CC) -std=c11 -O2 -DSQLITE_OMIT_LOAD_EXTENSION -c "$<" -o "$@"

$(BUILD)/duel-fixture: $(NATIVE_SOURCES) $(wildcard native/*.h) $(BUILD)/libocgcore.so $(BUILD)/sqlite.o upstream.lock Makefile
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -isystem "$(CORE)" -isystem "$(SQLITE)" \
		$(NATIVE_SOURCES) "$(BUILD)/sqlite.o" -L "$(BUILD)" -locgcore -Wl,-rpath,'$$ORIGIN' -pthread -lm -o "$@"

check: all $(BUILD)/protocol-test
	"$(BUILD)/protocol-test"
	bash tests/fixture.sh "$(BUILD)/duel-fixture" "$(INPUTS)" "$(BUILD)"
	python3 tests/worker.py "$(BUILD)/duel-worker" "$(INPUTS)"

$(BUILD)/protocol-test: tests/protocol.cpp native/protocol.cpp native/protocol.h $(CORE)/common.h Makefile | $(BUILD)
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I native -isystem "$(CORE)" \
		tests/protocol.cpp native/protocol.cpp -o "$@"

$(BUILD)/duel-worker: native/worker/main.cpp native/host.h native/protocol.cpp native/protocol.h $(BUILD)/libocgcore.so $(BUILD)/sqlite.o
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Werror -Inative -isystem "$(CORE)" -isystem "$(SQLITE)" \
		native/worker/main.cpp native/protocol.cpp "$(BUILD)/sqlite.o" -L "$(BUILD)" -locgcore -Wl,-rpath,'$$ORIGIN' -pthread -lm -o "$@"

all: $(BUILD)/duel-worker

$(BUILD)/foundational-protocol-test: tests/foundational_protocol.cpp native/protocol.cpp native/protocol.h $(CORE)/common.h Makefile | $(BUILD)
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Werror -I native -isystem "$(CORE)" tests/foundational_protocol.cpp native/protocol.cpp -o "$@"

.PHONY: check-foundational
check-foundational: $(BUILD)/duel-worker $(BUILD)/foundational-protocol-test
	"$(BUILD)/foundational-protocol-test"
	python3 qualification/foundational/run.py "$(BUILD)/duel-worker" "$(INPUTS)" --output "$(BUILD)/foundational.json"
	python3 qualification/foundational/corrective.py "$(BUILD)/duel-worker" "$(INPUTS)" --output "$(BUILD)/corrective.json"

check: check-foundational
