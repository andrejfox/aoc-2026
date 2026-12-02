CC = g++
CFLAGS = -std=c++23 -O3
LIBS = -lm

${name}: ${name}.cpp
	@printf "\033[90mcompiling %s...\033[0m\n" "$<"
	@${CC} ${CFLAGS} -o $@ $< ${LIBS}

r: ${name}
	@start=$$(date +%s%N); \
	./${name}; \
	end=$$(date +%s%N); \
	awk -v d="$$((end - start))" 'BEGIN { \
		if (d < 1e3)      printf "\n\033[90m─── %d ns ───\033[0m\n", d; \
		else if (d < 1e6) printf "\n\033[90m─── %.2f µs ───\033[0m\n", d / 1e3; \
		else if (d < 1e9) printf "\n\033[90m─── %.2f ms ───\033[0m\n", d / 1e6; \
		else              printf "\n\033[90m─── %.2f s ───\033[0m\n", d / 1e9; \
	}'

clean:
	@rm -fr day?_? day??_?