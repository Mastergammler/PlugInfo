default: build

.PHONEY: run
run: build
	#.build/pluginfo testfiles/PluginTesting.RPP
	#.build/pluginfo testfiles/RealLifeExample.RPP
	.build/pluginfo testfiles/RealLifeSlim.RPP

build:
	ninja .build/pluginfo 





