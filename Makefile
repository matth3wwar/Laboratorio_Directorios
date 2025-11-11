GCC = gcc
CFLAGS = -lm

PROGRAMAS = lab01

All: $(PROGRAMAS)

lab01:
	$(GCC) $(CLFAGS) $@.c -o $@

clean:
	$(RM) $(PROGRAMAS)
