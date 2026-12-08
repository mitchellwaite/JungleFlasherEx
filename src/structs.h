// JungleFlasher's own native structs that aren't identified yet: placeholders with the reference's names and
// sizes, so that the stubs' signatures are the reference's (match_il.py compares a native struct's size).
// Replace each with its real declaration when the functions that use it are written.

#pragma once

struct GStruct3 { unsigned char data[44]; };    // smethod_7 to 21: the drive command's context
struct GStruct4 { unsigned char data[14]; };    // smethod_8, 11 to 13: two per command (task file registers?)
struct GStruct6 { unsigned char data[8]; };     // smethod_19 (logging)
struct GStruct7 { unsigned char data[22]; };    // smethod_20
struct GStruct86                                // smethod_81 to 86: an ATA channel found on the PCI bus
{
	unsigned short port;                        // +0: the command block's base port (0x1F0, 0x170, a BAR)
	unsigned char flag2;                        // +2
	unsigned char flag3;                        // +3: 1 for the secondary channel
	unsigned char drive;                        // +4: 0xA0 (master) or 0xB0 (slave)
	unsigned char rest[67];
};
struct GStruct99 { unsigned char data[324]; };  // smethod_118
struct GStruct121 { unsigned char data[20]; };  // smethod_158 (portio)
