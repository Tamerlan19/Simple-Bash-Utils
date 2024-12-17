.PHONY: all build rebuild style-fix style-check s21_cat cppcheck clean

CC= gcc
CCFLAGS = -Werror -Wall -Wextra -std=c11
SRC_DIR = ./
SOURCES = $(SRC_DIR)/grep.c $(SRC_DIR)/grep.h
BUILD_DIR= ./
OBJS = grep.o
LINTER_FILE = ../../materials/linters/.clang-format
BUILD = s21_grep


all: style-check cppcheck clean s21_grep

s21_grep: grep.o grep.h
	$(CC) $(CCFLAGS) $(SRC_DIR)/$< -o $(BUILD_DIR)/$(BUILD)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

rebuild: clean all

clean:
	rm -f $(OBJS) $(SRC_DIR)/$(BUILD)

style-fix:
	@cp $(LINTER_FILE) ./
	@for src in $(SOURCES) ; do \
		echo "####Formatting $$src..." ; \
		clang-format -i "$(SRC_DIR)/$$src" ; \
	done
	@echo "Done"

style-check:
	@cp $(LINTER_FILE) ./
	@for src in $(SOURCES) ; do \
		echo "####Check format for file $$src..." ; \
		clang-format -n "$(SRC_DIR)/$$src" ; \
	done
	@echo "Style check passed."

cppcheck:
		@FLS="" ; \
		for src in $(SOURCES)  ; do \
			FLS="$$FLS $(SRC_DIR)$$src" ; \
		done ;\
		echo "### Test cppcheck for files: $$FLS..."; \
		cppcheck --enable=all --suppress=missingIncludeSystem --std=c11 $$FLS ; \
		echo "cppcheck control passed."

tests:
		./run_test_grep.sh ./s21_grep
