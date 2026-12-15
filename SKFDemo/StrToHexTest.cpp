#include "StrToHexTest.h"

unsigned long StrToHex(char *pStr, unsigned long ulStrLen, unsigned char *pbHex)
{
	unsigned long i;

	if (ulStrLen == 0)
		return 0;
	if (!pbHex || !pStr || ulStrLen % 2)
		return -1;
	for (i = 0; i < ulStrLen; i++)
	{
		if (i % 2 == 0)
		{
			if (pStr[i] >= '0' && pStr[i] <= '9')
				pbHex[i / 2] = (pStr[i] - 0x30) << 4;
			else if (pStr[i] >= 'A' && pStr[i] <= 'F')
				pbHex[i / 2] = (pStr[i] - 0x37) << 4;
			else if (pStr[i] >= 'a' && pStr[i] <= 'f')
				pbHex[i / 2] = (pStr[i] - 0x57) << 4;
			else
				return -1;//WTCRYPT_DATA_ERR;
		}
		else
		{
			if (pStr[i] >= '0' && pStr[i] <= '9')
				pbHex[i / 2] |= pStr[i] - 0x30;
			else if (pStr[i] >= 'A' && pStr[i] <= 'F')
				pbHex[i / 2] |= pStr[i] - 0x37;
			else if (pStr[i] >= 'a' && pStr[i] <= 'f')
				pbHex[i / 2] |= pStr[i] - 0x57;
			else
				return -1;//WTCRYPT_DATA_ERR;
		}
	}
	return 0;
}


void HexToStr(unsigned char *pbHex, unsigned long ulHexLen, char *pbStr)
{
	unsigned long i;
	unsigned char ucHigh, ucLow;

	if (ulHexLen == 0)
		return;
	if (!pbHex || !pbStr)
		return;
	for (i = 0; i < ulHexLen; i++)
	{
		ucHigh = (pbHex[i] & 0xf0) >> 4;                // the high half byte
		ucLow = pbHex[i] & 0x0f;                        // the low half byte

		if (ucHigh <= 9)// && ucHigh>=0)                // 0-9
			pbStr[2 * i] = ucHigh + 0x30;
		else                                                        // A-F
			pbStr[2 * i] = ucHigh + 0x37;

		if (ucLow <= 9)//ucLow>=0 && 
			pbStr[2 * i + 1] = ucLow + 0x30;
		else
			pbStr[2 * i + 1] = ucLow + 0x37;
	}
}
