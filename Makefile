CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -g -Isrc
DS      = src/data_structures/stack.c src/data_structures/queue.c
SVC     = src/services/router_service.c
UI      = src/presentation/menu.c src/presentation/display.c
BUILD   = build

all: packet_router

packet_router: main.c $(DS) $(SVC) $(UI)
	$(CC) $(CFLAGS) main.c $(DS) $(SVC) $(UI) -o $@

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/test_stack: tests/test_stack.c src/data_structures/stack.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/test_queue: tests/test_queue.c src/data_structures/queue.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/test_router: tests/test_router.c $(DS) $(SVC) | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

test: $(BUILD)/test_stack $(BUILD)/test_queue $(BUILD)/test_router
	./$(BUILD)/test_stack
	./$(BUILD)/test_queue
	./$(BUILD)/test_router

clean:
	rm -rf $(BUILD) packet_router

.PHONY: all test clean
