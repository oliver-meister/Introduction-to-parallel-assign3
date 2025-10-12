sieve-of-eratosthenes: sieve-of-eratosthenes.c
	cc -Wall -std=c11 -fopenmp sieve-of-eratosthenes.c -o sieve-of-eratosthenes -lm

Game_Of_Life: Game_Of_Life.c
	cc -Wall -std=c11 -fopenmp Game_Of_Life.c -o Game_Of_Life -lm 

Matrix_Multiplication: Matrix_Multiplication.c
	cc -Wall -std=c11 -fopenmp Matrix_Multiplication.c -o Matrix_Multiplication -lm 

Back_Substitution: Back_Substitution.c
	cc -Wall -std=c11 -fopenmp Back_Substitution.c -o Back_Substitution -lm 


test_sieve-of-eratosthenes: sieve-of-eratosthenes
	@for threads in 1 2 4 8 16 32; do \
		for Max in 10 100 1000 10000 100000 1000000 5000000; do \
			echo "Running with threads=$$threads Max=$$Max"; \
			./sieve-of-eratosthenes $$Max $$threads; \
		done \
	done

test_Game_Of_Life: Game_Of_Life
	@ for threads in 1 2 4 8 16 32; do \
		for N in 64 1024 4096; do \
			for T in 1000 2000; do \
				echo "Running with threads=$$threads N=$$N T=$$T"; \
				./Game_Of_Life $$threads $$N $$T; \
			done \
		done \
	done


test_Matrix_Multiplication: Matrix_Multiplication
	@for threads in 1 2 4 8 16 32; do \
		for dim in 64 256 512 1024; do \
			echo "Running with threads=$$threads dim=$$dim"; \
			./Matrix_Multiplication $$threads $$dim; \
		done \
	done

clean:
	$(RM) sieve-of-eratosthenes
	$(RM) Matrix_Multiplication
	$(RM) Game_Of_Life
	$(RM) Back_Substitution