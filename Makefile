default: build

.PHONEY: run
run: build
	#.build/pluginfo testfiles/PluginTesting.RPP
	#.build/pluginfo testfiles/RealLifeExample.RPP
	#.build/pluginfo testfiles/RealLifeSlim.RPP
	.build/pluginfo testfiles/26Christmas.RPP

decode: build-decode
	#.build/decode '.fileout/[3] High Life - S3 - BIAS Pedal_x64.dll.b64'
	#.build/decode '.fileout/[10] Pad accents - Kontakt 7.vst3.b64'
	.build/decode '.fileout/[1] Piano - Kontakt 7.vst3.psbin'

build:
	ninja .build/pluginfo 

build-decode:
	ninja .build/decode

debug-decode: 
	gdb --args .build/decode '.fileout/[1] Piano - Kontakt 7.vst3.psbin'

