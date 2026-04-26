.PHONY: all clean assembler parser executor lexer test

all: lexer assembler parser executor

lexer:
	$(MAKE) -C lexer

assembler:
	$(MAKE) -C assembler

parser:
	$(MAKE) -C parser

executor:
	$(MAKE) -C executor

clean:
	$(MAKE) -C lexer clean
	$(MAKE) -C assembler clean
	$(MAKE) -C parser clean
	$(MAKE) -C executor clean
	rm -f **/**.asm **/**.mem *.asm *.mem
