default: build

.PHONEY: run
run: build
	.build/pluginfo testfiles/blockout.md

build:
	ninja .build/pluginfo 





