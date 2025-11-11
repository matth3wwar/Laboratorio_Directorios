GCC = gcc
CFLAGS = -lm

PROGRAMAS = lab01 lab02

All: $(PROGRAMAS)

lab01:
	$(GCC) $(CLFAGS) $@.c -o $@

lab02:
	$(GCC) $(CLFAGS) $@.c -o $@

clean:
	$(RM) $(PROGRAMAS)
