	.include "asm/macros.inc"

	.syntax unified
	.text
	.arm

	.global RomHeader
RomHeader:
	b Start
	@ Keep only the cartridge logo from the local dump.
	.incbin "baserom.gba", 4, 0x9C
	.ascii "SHINING SOUL", "AU2P", "8P"
	.byte 0x96, 0, 0
	.zero 7
	.byte 0, 0x3E, 0, 0
