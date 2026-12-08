// JungleFlasher's search for the drive's ATA channel: SetupAPI device enumeration and a PCI bus scan
// (reference: <Module>::smethod_81 to 87).
// A stub (its body calls PilotStub()) has the reference's signature and is replaced by the function
// when it is written; reference names (smethod_N) until then, paired by name (src/pairs.txt).

#include <windows.h>
#include <string.h>
#include "structs.h"

#using <mscorlib.dll>

void PilotStub();
unsigned int smethod_153();                 // portio.cpp: read the PCI configuration data port (0xCFC)
void smethod_156(unsigned int uint_2);      // portio.cpp: write the PCI configuration address port (0xCF8)
unsigned int smethod_157();                 // portio.cpp: the last PCI bus number

int smethod_81(GStruct86* pGstruct86_0, int int_43, unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

int smethod_82(GStruct86* pGstruct86_0, int int_43, unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

int smethod_83(GStruct86* pGstruct86_0, int int_43, unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

int smethod_84(GStruct86* pGstruct86_0, int int_43, unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

// Scans the PCI bus through the portio driver's configuration-space access (address to 0xCF8, data from
// 0xCFC) for ATA channels: three VIA SATA controllers by device ID, then any IDE controller (class 01/01),
// whose mode the table of known controllers (vendor and device ID, mode) gives: legacy ports 0x1F0/0x170
// for a channel in compatibility mode, else the I/O BARs. Fills channels[count...max] and returns the new
// count. The table is generated (work/src_gen/setupdi_arrays.inc, JungleFlasher's data).
int FindPciAtaChannels(GStruct86* channels, int count, unsigned short max)       // smethod_85
{
#include "../work/src_gen/setupdi_arrays.inc"
	unsigned char cfg[40];
	unsigned int reg;
	unsigned int type;
	unsigned int found;
	unsigned int bars1, bars2, bars3;
	unsigned int port1, port2, port3;
	int bus, dev, func;
	int addr;
	int maxBus;

	memset(cfg, 0, 40);
	type = 0;
	found = 0;
	maxBus = smethod_157();
	for (bus = 0; bus <= maxBus; bus++)
	{
		for (dev = 0; dev <= 31; dev++)
		{
			for (func = 0; func <= 7; func++)
			{
				memset(cfg, 0, 40);
				for (reg = 0; reg <= 36; reg += 4)
				{
					addr = (((((bus | 0xFFFF8000) * 32) | (unsigned short)dev) * 8 | (unsigned short)func) << 8) | (reg & 0xFFFFFFFC);
					smethod_156(addr);
					*(unsigned int*)(cfg + reg) = smethod_153();
				}
				if (cfg[0] == 0xFF && cfg[1] == 0xFF)
					continue;
				if (cfg[3] == 0x32 && cfg[2] == 0x49)
				{
					bars1 = 0;
					if ((cfg[14] & 0x7F) == 0)
						bars1 = 6;
					if ((cfg[14] & 0x7F) == 1)
						bars1 = 1;
					for (reg = 0; reg < bars1; reg++)
					{
						if ((cfg[reg * 4 + 16] & 1) == 1)
						{
							port1 = 0;
							port1 = cfg[reg * 4 + 17] << 8;
							port1 += cfg[reg * 4 + 16] & 0xFC;
							if (reg == 0)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].flag2 = 1;
								channels[count].flag3 = 0;
								channels[count].drive = 0xA0;
								count++;
							}
							else if (reg == 1)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].flag2 = 1;
								channels[count].flag3 = 0;
								channels[count].drive = 0xA0;
								count++;
							}
							else if (reg == 2)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].flag2 = 0;
								channels[count].flag3 = 0;
								channels[count].drive = 0xA0;
								count++;
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].flag2 = 0;
								channels[count].flag3 = 0;
								channels[count].drive = 0xB0;
								count++;
							}
						}
					}
				}
				if ((cfg[3] == 0x05 && cfg[2] == 0x91) || (cfg[3] == 0x31 && cfg[2] == 0x49) || (cfg[3] == 0x52 && cfg[2] == 0x87))
				{
					bars2 = 0;
					if ((cfg[14] & 0x7F) == 0)
						bars2 = 6;
					if ((cfg[14] & 0x7F) == 1)
						bars2 = 1;
					for (reg = 0; reg < bars2; reg++)
					{
						if ((cfg[reg * 4 + 16] & 1) == 1)
						{
							port2 = 0;
							port2 = cfg[reg * 4 + 17] << 8;
							port2 += cfg[reg * 4 + 16] & 0xFC;
							if (reg == 0)
							{
								if (count > max)
									return count;
								channels[count].port = port2;
								channels[count].flag2 = 1;
								channels[count].flag3 = 0;
								channels[count].drive = 0xA0;   // the release doesn't count this one
							}
							else if (reg == 2)
							{
								if (count > max)
									return count;
								channels[count].port = port2;
								channels[count].flag2 = 1;
								channels[count].flag3 = 0;
								channels[count].drive = 0xA0;
								count++;
							}
						}
					}
				}
				if (cfg[11] == 1 && cfg[10] == 1)
				{
					for (reg = 0; reg < 3678; reg += 6)
					{
						if (cfg[0] == blk15[reg] && cfg[1] == blk15[reg + 1] && cfg[2] == blk15[reg + 2] && cfg[3] == blk15[reg + 3])
						{
							type = blk15[reg + 4];
							break;
						}
					}
					if (reg == 3678)
						type = 2;
					found = 1;
					if ((cfg[9] & 1) == 0)
					{
						if (type == 0 || type == 2)
						{
							if (count > max)
								return count;
							channels[count].flag2 = 1;
							channels[count].port = 0x1F0;
							channels[count].flag2 = 0;
							channels[count].flag3 = 0;
							channels[count].drive = 0xA0;
							count++;
							if (count > max)
								return count;
							channels[count].port = 0x1F0;
							channels[count].flag2 = 0;
							channels[count].flag3 = 0;
							channels[count].drive = 0xB0;
							count++;
							found = 0;
						}
						else if (type == 1)
						{
							if (count > max)
								return count;
							channels[count].port = 0x1F0;
							channels[count].flag2 = 1;
							channels[count].flag3 = 0;
							channels[count].drive = 0xA0;
							count++;
							found = 0;
						}
					}
					if ((cfg[9] & 4) == 0)
					{
						if (type == 0 || type == 2)
						{
							if (count > max)
								return count;
							channels[count].port = 0x170;
							channels[count].flag2 = 0;
							channels[count].flag3 = 1;
							channels[count].drive = 0xA0;
							count++;
							if (count > max)
								return count;
							channels[count].port = 0x170;
							channels[count].flag2 = 0;
							channels[count].flag3 = 1;
							channels[count].drive = 0xB0;
							count++;
							found = 0;
						}
						else if (type == 1)
						{
							if (count > max)
								return count;
							channels[count].port = 0x170;
							channels[count].flag2 = 1;
							channels[count].flag3 = 1;
							channels[count].drive = 0xA0;
							count++;
							found = 0;
						}
					}
					if (found == 1)
					{
						bars3 = 0;
						if ((cfg[14] & 0x7F) == 0)
							bars3 = 6;
						if ((cfg[14] & 0x7F) == 1)
							bars3 = 1;
						for (reg = 0; reg < bars3; reg++)
						{
							if (cfg[reg * 4 + 16] + cfg[reg * 4 + 17] + cfg[reg * 4 + 18] + cfg[reg * 4 + 19] == 0)
								break;
							if ((cfg[reg * 4 + 16] & 1) == 1)
							{
								port3 = 0;
								port3 = cfg[reg * 4 + 17] << 8;
								port3 += cfg[reg * 4 + 16] & 0xFC;
								if (reg == 0 && (type == 1 || type == 2))
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].flag2 = 1;
									channels[count].flag3 = 0;
									channels[count].drive = 0xA0;
									count++;
								}
								else if (reg == 0 && type == 0)
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].flag2 = 0;
									channels[count].flag3 = 0;
									channels[count].drive = 0xA0;
									count++;
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].flag2 = 0;
									channels[count].flag3 = 0;
									channels[count].drive = 0xB0;
									count++;
								}
								else if (reg == 2 && (type == 1 || type == 2))
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].flag2 = 1;
									channels[count].flag3 = 1;
									channels[count].drive = 0xA0;
									count++;
								}
								else if (reg == 2 && type == 0)
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].flag2 = 0;
									channels[count].flag3 = 1;
									channels[count].drive = 0xA0;
									count++;
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].flag2 = 0;
									channels[count].flag3 = 1;
									channels[count].drive = 0xB0;
									count++;
								}
							}
						}
					}
				}
			}
		}
	}
	return count;
}

int smethod_86(GStruct86* pGstruct86_0, int int_43, unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

int smethod_87()
{
	PilotStub();
	return 0;
}
