CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
.PHONY: check clean
check: test_platform_profile test_f12_parser
	./test_platform_profile
	./test_f12_parser
test_platform_profile: platform/a2core_platform_profile.c tests/test_platform_profile.c
	$(CC) $(CFLAGS) $^ -o $@
test_f12_parser: rmi4/a2_rmi4_f12_parser.c tests/test_f12_parser.c
	$(CC) $(CFLAGS) $^ -o $@
clean:
	rm -f test_platform_profile test_f12_parser
