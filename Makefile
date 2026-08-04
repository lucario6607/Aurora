EXE := aurora
BUILD_OPTIONS := -march=x86-64-v3 -O3 -std=c++17 -Wno-deprecated-declarations
# Prefer LLVM's linker WHEN IT EXISTS: the Windows OpenBench worker builds via MSYS2
# make, which does not set OS=Windows_NT, so without this MSYS2's coreutils link.exe
# shadows the real linker and the build dies with LNK1104. Guard on availability --
# hardcoding it breaks any worker without lld installed (most Linux boxes), which
# would fail the build outright with "invalid linker name in argument -fuse-ld=lld".
HAS_LLD := $(shell command -v ld.lld 2>/dev/null || command -v lld 2>/dev/null)
ifneq ($(HAS_LLD),)
    BUILD_OPTIONS += -fuse-ld=lld
endif

ifneq ($(exe),)
    EXE := $(exe)
endif

ifeq ($(OS),Windows_NT)
    override EXE := $(EXE).exe
endif

GIT_BRANCH := $(shell git rev-parse --abbrev-ref HEAD)
GIT_HASH := $(GIT_BRANCH)-$(shell git rev-parse --short HEAD)
GIT_DIFF := $(shell git diff --shortstat)

ifneq ($(GIT_DIFF),)
    GIT_TREE_HASH := $(shell git rev-parse --short=7 $(word 1, $(shell git add -u && git write-tree && git reset)))
    override GIT_HASH := $(GIT_HASH)-$(GIT_TREE_HASH)-dirty
endif

build:
	clang++ aurora.cpp external/Fathom-1.0/src/tbprobe.cpp -o $(EXE) -DGIT_HASH=\"$(GIT_HASH)\" $(BUILD_OPTIONS)
bench: build
	./$(EXE) bench
hash:
	@echo $(GIT_HASH)
dev:
	clang++ aurora.cpp external/Fathom-1.0/src/tbprobe.cpp -o $(EXE) -DGIT_HASH=\"$(GIT_HASH)\" $(BUILD_OPTIONS) -DDEV