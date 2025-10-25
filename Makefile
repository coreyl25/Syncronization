CC = gcc
CFLAGS = -Wall -pthread
TARGETS = unbounded_buffer bounded_buffer multiple_prodcon

all: $(TARGETS)

unbounded_buffer: unbounded_buffer.c
	$(CC) $(CFLAGS) -o unbounded_buffer unbounded_buffer.c

bounded_buffer: bounded_buffer.c
	$(CC) $(CFLAGS) -o bounded_buffer bounded_buffer.c

multiple_prodcon: multiple_prodcon.c
	$(CC) $(CFLAGS) -o multiple_prodcon multiple_prodcon.c

clean:
	rm -f $(TARGETS)

test: all
	@echo "Running Unbounded Buffer Test..."
	@./unbounded_buffer
	@echo "\n\nRunning Bounded Buffer Test..."
	@./bounded_buffer
	@echo "\n\nRunning Multiple Producer-Consumer Test..."
	@./multiple_prodcon

.PHONY: all clean test