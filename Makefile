sieve-of-eratosthenes: sieve-of-eratosthenes.c
	cc -Wall -std=c11 -fopenmp sieve-of-eratosthenes.c -o sieve-of-eratosthenes -lm

test_sieve-of-eratosthenes: sieve-of-eratosthenes
	@for threads in 1 2 4 8 16 32; do \
		for Max in 10 100 1000 10000 100000 1000000 5000000; do \
			echo "Running with threads=$$threads Max=$$Max"; \
			./sieve-of-eratosthenes $$Max $$threads; \
		done \
	done

clean:
	$(RM) numerical-integration
	$(RM) sieve-of-eratosthenes
	$(RM) benchmark_example
	$(RM) bench_dbg