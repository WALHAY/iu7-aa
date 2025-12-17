BUILD  = ./build

.PHONY: build-debug build-release clean unit-testing format

build-debug:
	@mkdir -p $(BUILD)
	@cd $(BUILD) && cmake -DCMAKE_BUILD_TYPE=Debug .. && make

build-release:
	@mkdir -p $(BUILD)
	@cd $(BUILD) && cmake -DCMAKE_BUILD_TYPE=Release .. && make

clean:
	@rm -rf $(BUILD)
	@rm *.json
	@rm -r ready

format:
	@find . -iname "*.cxx" -exec clang-format --style=LLVM -i {} \;
	@find . -iname "*.hpp" -exec clang-format --style=LLVM -i {} \;
	@shfmt -w .
	@echo "Source files formatted"

unit-testing: build-debug
	@./build/lab06_tests --gtest_output=json
	@./collect-units.sh
