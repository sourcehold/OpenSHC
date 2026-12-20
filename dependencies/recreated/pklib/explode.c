/*****************************************************************************/
/* explode.c                                                                 */
/*---------------------------------------------------------------------------*/
/* PKWARE Data Compression Library 1.11 for Win32, as Stronghold Crusader    */
/* links it, rewritten so that Visual C++ 2.0 (cl 9.00, /O2) gives the       */
/* original's code (see dependencies/recreated/README.md).                   */
/* Based on pklib by Ladislav Zezula (dependencies/pklib, MIT license).      */
/*****************************************************************************/

#include "pklib.h"

/* Visual C++ 2.0 picks registers, operand order and the stack layout partly */
/* by how many symbols the file has declared before a function. The padN_*   */
/* externs are never defined or used; they put each function at the count   */
/* that gives the original's code.                                           */

unsigned long Expand(TDcmpStruct *pWork);
unsigned long DecodeLit(TDcmpStruct *pWork);
unsigned long DecodeDist(TDcmpStruct *pWork, unsigned long dwLength);
int WasteBits(TDcmpStruct *pWork, unsigned long nBits);
void GenDecodeTabs(long count, unsigned char *bits, unsigned char *pCode, unsigned char *buffer2);
void GenAscTabs(TDcmpStruct *pWork);
void pk_memcpy(void *dest, void *src, unsigned int count);

unsigned char explode_DistBits[0x40] =
{
    0x02, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06,
    0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08
};
unsigned char explode_DistCode[0x40] =
{
    0x03, 0x0D, 0x05, 0x19, 0x09, 0x11, 0x01, 0x3E, 0x1E, 0x2E, 0x0E, 0x36, 0x16, 0x26, 0x06, 0x3A,
    0x1A, 0x2A, 0x0A, 0x32, 0x12, 0x22, 0x42, 0x02, 0x7C, 0x3C, 0x5C, 0x1C, 0x6C, 0x2C, 0x4C, 0x0C,
    0x74, 0x34, 0x54, 0x14, 0x64, 0x24, 0x44, 0x04, 0x78, 0x38, 0x58, 0x18, 0x68, 0x28, 0x48, 0x08,
    0xF0, 0x70, 0xB0, 0x30, 0xD0, 0x50, 0x90, 0x10, 0xE0, 0x60, 0xA0, 0x20, 0xC0, 0x40, 0x80, 0x00
};
unsigned char explode_ExLenBits[0x10] =
{
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
};
unsigned short explode_LenBase[0x10] =
{
    0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007,
    0x0008, 0x000A, 0x000E, 0x0016, 0x0026, 0x0046, 0x0086, 0x0106
};
unsigned char explode_LenBits[0x10] =
{
    0x03, 0x02, 0x03, 0x03, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x07, 0x07
};
unsigned char explode_LenCode[0x10] =
{
    0x05, 0x03, 0x01, 0x06, 0x0A, 0x02, 0x0C, 0x14, 0x04, 0x18, 0x08, 0x30, 0x10, 0x20, 0x40, 0x00
};
unsigned char explode_ChBitsAsc[0x100] =
{
    0x0B, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x08, 0x07, 0x0C, 0x0C, 0x07, 0x0C, 0x0C,
    0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0D, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
    0x04, 0x0A, 0x08, 0x0C, 0x0A, 0x0C, 0x0A, 0x08, 0x07, 0x07, 0x08, 0x09, 0x07, 0x06, 0x07, 0x08,
    0x07, 0x06, 0x07, 0x07, 0x07, 0x07, 0x08, 0x07, 0x07, 0x08, 0x08, 0x0C, 0x0B, 0x07, 0x09, 0x0B,
    0x0C, 0x06, 0x07, 0x06, 0x06, 0x05, 0x07, 0x08, 0x08, 0x06, 0x0B, 0x09, 0x06, 0x07, 0x06, 0x06,
    0x07, 0x0B, 0x06, 0x06, 0x06, 0x07, 0x09, 0x08, 0x09, 0x09, 0x0B, 0x08, 0x0B, 0x09, 0x0C, 0x08,
    0x0C, 0x05, 0x06, 0x06, 0x06, 0x05, 0x06, 0x06, 0x06, 0x05, 0x0B, 0x07, 0x05, 0x06, 0x05, 0x05,
    0x06, 0x0A, 0x05, 0x05, 0x05, 0x05, 0x08, 0x07, 0x08, 0x08, 0x0A, 0x0B, 0x0B, 0x0C, 0x0C, 0x0C,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D,
    0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
    0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
    0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
    0x0D, 0x0C, 0x0D, 0x0D, 0x0D, 0x0C, 0x0D, 0x0D, 0x0D, 0x0C, 0x0D, 0x0D, 0x0D, 0x0D, 0x0C, 0x0D,
    0x0D, 0x0D, 0x0C, 0x0C, 0x0C, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D
};
unsigned short explode_ChCodeAsc[0x100] =
{
    0x0490, 0x0FE0, 0x07E0, 0x0BE0, 0x03E0, 0x0DE0, 0x05E0, 0x09E0,
    0x01E0, 0x00B8, 0x0062, 0x0EE0, 0x06E0, 0x0022, 0x0AE0, 0x02E0,
    0x0CE0, 0x04E0, 0x08E0, 0x00E0, 0x0F60, 0x0760, 0x0B60, 0x0360,
    0x0D60, 0x0560, 0x1240, 0x0960, 0x0160, 0x0E60, 0x0660, 0x0A60,
    0x000F, 0x0250, 0x0038, 0x0260, 0x0050, 0x0C60, 0x0390, 0x00D8,
    0x0042, 0x0002, 0x0058, 0x01B0, 0x007C, 0x0029, 0x003C, 0x0098,
    0x005C, 0x0009, 0x001C, 0x006C, 0x002C, 0x004C, 0x0018, 0x000C,
    0x0074, 0x00E8, 0x0068, 0x0460, 0x0090, 0x0034, 0x00B0, 0x0710,
    0x0860, 0x0031, 0x0054, 0x0011, 0x0021, 0x0017, 0x0014, 0x00A8,
    0x0028, 0x0001, 0x0310, 0x0130, 0x003E, 0x0064, 0x001E, 0x002E,
    0x0024, 0x0510, 0x000E, 0x0036, 0x0016, 0x0044, 0x0030, 0x00C8,
    0x01D0, 0x00D0, 0x0110, 0x0048, 0x0610, 0x0150, 0x0060, 0x0088,
    0x0FA0, 0x0007, 0x0026, 0x0006, 0x003A, 0x001B, 0x001A, 0x002A,
    0x000A, 0x000B, 0x0210, 0x0004, 0x0013, 0x0032, 0x0003, 0x001D,
    0x0012, 0x0190, 0x000D, 0x0015, 0x0005, 0x0019, 0x0008, 0x0078,
    0x00F0, 0x0070, 0x0290, 0x0410, 0x0010, 0x07A0, 0x0BA0, 0x03A0,
    0x0240, 0x1C40, 0x0C40, 0x1440, 0x0440, 0x1840, 0x0840, 0x1040,
    0x0040, 0x1F80, 0x0F80, 0x1780, 0x0780, 0x1B80, 0x0B80, 0x1380,
    0x0380, 0x1D80, 0x0D80, 0x1580, 0x0580, 0x1980, 0x0980, 0x1180,
    0x0180, 0x1E80, 0x0E80, 0x1680, 0x0680, 0x1A80, 0x0A80, 0x1280,
    0x0280, 0x1C80, 0x0C80, 0x1480, 0x0480, 0x1880, 0x0880, 0x1080,
    0x0080, 0x1F00, 0x0F00, 0x1700, 0x0700, 0x1B00, 0x0B00, 0x1300,
    0x0DA0, 0x05A0, 0x09A0, 0x01A0, 0x0EA0, 0x06A0, 0x0AA0, 0x02A0,
    0x0CA0, 0x04A0, 0x08A0, 0x00A0, 0x0F20, 0x0720, 0x0B20, 0x0320,
    0x0D20, 0x0520, 0x0920, 0x0120, 0x0E20, 0x0620, 0x0A20, 0x0220,
    0x0C20, 0x0420, 0x0820, 0x0020, 0x0FC0, 0x07C0, 0x0BC0, 0x03C0,
    0x0DC0, 0x05C0, 0x09C0, 0x01C0, 0x0EC0, 0x06C0, 0x0AC0, 0x02C0,
    0x0CC0, 0x04C0, 0x08C0, 0x00C0, 0x0F40, 0x0740, 0x0B40, 0x0340,
    0x0300, 0x0D40, 0x1D00, 0x0D00, 0x1500, 0x0540, 0x0500, 0x1900,
    0x0900, 0x0940, 0x1100, 0x0100, 0x1E00, 0x0E00, 0x0140, 0x1600,
    0x0600, 0x1A00, 0x0E40, 0x0640, 0x0A40, 0x0A00, 0x1200, 0x0200,
    0x1C00, 0x0C00, 0x1400, 0x0400, 0x1800, 0x0800, 0x1000, 0x0000
};
static char Copyright[] = "PKWARE Data Compression Library for Win32\r\n"
                         "Copyright 1989-1995 PKWARE Inc.  All Rights Reserved.\r\n"
                         "Patent No. 5,051,745\r\n"
                         "PKWARE Data Compression Library Reg. U.S. Pat. and Tm. Off.\r\n"
                         "Version 1.11";

unsigned int PKEXPORT explode(
    unsigned int (*read_buf)(char *buf, unsigned int *size, void *param),
    void (*write_buf)(char *buf, unsigned int *size, void *param),
    char *work_buf,
    void *param)
{
    TDcmpStruct *pWork = (TDcmpStruct *)work_buf;

    pWork->read_buf = read_buf;
    pWork->write_buf = write_buf;
    pWork->param = param;
    pWork->in_pos = 0x800;
    pWork->in_bytes = pWork->read_buf((char *)pWork->in_buff, &pWork->in_pos, pWork->param);
    if (pWork->in_bytes <= 4)
        return CMP_BAD_DATA;

    pWork->ctype = pWork->in_buff[0];
    pWork->dsize_bits = pWork->in_buff[1];
    pWork->bit_buff = pWork->in_buff[2];
    pWork->extra_bits = 0;
    pWork->in_pos = 3;

    if (pWork->dsize_bits < 4 || pWork->dsize_bits > 6)
        return CMP_INVALID_DICTSIZE;

    pWork->dsize_mask = 0xFFFF >> (0x10 - pWork->dsize_bits);

    if (pWork->ctype != CMP_BINARY)
    {
        if (pWork->ctype != CMP_ASCII)
            return CMP_INVALID_MODE;

        pk_memcpy(pWork->ChBitsAsc, explode_ChBitsAsc, sizeof(pWork->ChBitsAsc));
        GenAscTabs(pWork);
    }

    pk_memcpy(pWork->LenBits, explode_LenBits, sizeof(pWork->LenBits));
    GenDecodeTabs(0x10, pWork->LenBits, explode_LenCode, pWork->LengthCodes);
    pk_memcpy(pWork->ExLenBits, explode_ExLenBits, sizeof(pWork->ExLenBits));
    pk_memcpy(pWork->LenBase, explode_LenBase, sizeof(pWork->LenBase));
    pk_memcpy(pWork->DistBits, explode_DistBits, sizeof(pWork->DistBits));
    GenDecodeTabs(0x40, pWork->DistBits, explode_DistCode, pWork->DistPosCodes);
    if (Expand(pWork) == 0x306)
        return CMP_ABORT;
    return CMP_NO_ERROR;
}

unsigned long Expand(TDcmpStruct *pWork)
{
    unsigned int copyBytes;
    unsigned long oneByte;

    pWork->outputPos = 0x1000;

    while ((oneByte = DecodeLit(pWork)) < 0x305)
    {
        if (oneByte < 0x100)
            pWork->out_buff[pWork->outputPos++] = (unsigned char)oneByte;
        else
        {
            unsigned char *source;
            unsigned char *target;
            unsigned long moveBack;

            oneByte -= 0xFE;
            if ((moveBack = DecodeDist(pWork, oneByte)) == 0)
            {
                oneByte = 0x306;
                break;
            }

            target = &pWork->out_buff[pWork->outputPos];
            source = target - moveBack;
            pWork->outputPos += oneByte;
            do
                *target++ = *source++;
            while (--oneByte);
        }

        if (pWork->outputPos >= 0x2000)
        {
            oneByte = 0x1000;
            pWork->write_buf((char *)&pWork->out_buff[0x1000], (unsigned int *)&oneByte, pWork->param);
            pk_memcpy(pWork->out_buff, &pWork->out_buff[0x1000], pWork->outputPos - 0x1000);
            pWork->outputPos -= 0x1000;
        }
    }

    copyBytes = pWork->outputPos - 0x1000;
    pWork->write_buf((char *)&pWork->out_buff[0x1000], &copyBytes, pWork->param);
    return oneByte;
}

extern int pad0_0, pad0_1, pad0_2, pad0_3, pad0_4, pad0_5, pad0_6, pad0_7, pad0_8, pad0_9;

unsigned long DecodeLit(TDcmpStruct *pWork)
{
    unsigned long value;
    unsigned char nBits;

    if (pWork->bit_buff & 1)
    {
        if (WasteBits(pWork, 1))
            return 0x306;
        value = pWork->LengthCodes[pWork->bit_buff & 0xFF];
        if (WasteBits(pWork, pWork->LenBits[value]))
            return 0x306;
        if ((nBits = pWork->ExLenBits[value]) != 0)
        {
            unsigned long val2 = pWork->bit_buff & ((1 << nBits) - 1);
            if (WasteBits(pWork, nBits))
            {
                if ((value + val2) != 0x10E)
                    return 0x306;
            }
            value = pWork->LenBase[value] + val2;
        }
        value += 0x100;
    }
    else
    {
        if (WasteBits(pWork, 1))
            return 0x306;
        if (pWork->ctype == CMP_BINARY)
        {
            value = pWork->bit_buff & 0xFF;
            if (WasteBits(pWork, 8))
                return 0x306;
        }
        else
        {
            if (pWork->bit_buff & 0xFF)
            {
                value = pWork->offs2C34[pWork->bit_buff & 0xFF];
                if (value == 0xFF)
                {
                    if (pWork->bit_buff & 0x3F)
                    {
                        if (WasteBits(pWork, 4))
                            return 0x306;
                        value = pWork->offs2D34[pWork->bit_buff & 0xFF];
                    }
                    else
                    {
                        if (WasteBits(pWork, 6))
                            return 0x306;
                        value = pWork->offs2E34[pWork->bit_buff & 0x7F];
                    }
                }
            }
            else
            {
                if (WasteBits(pWork, 8))
                    return 0x306;
                value = pWork->offs2EB4[pWork->bit_buff & 0xFF];
            }
            if (WasteBits(pWork, pWork->ChBitsAsc[value]))
                return 0x306;
        }
    }
    return value;
}

unsigned long DecodeDist(TDcmpStruct *pWork, unsigned long dwLength)
{
    int pos;
    pos = pWork->DistPosCodes[pWork->bit_buff & 0xFF];
    if (WasteBits(pWork, pWork->DistBits[pos]))
        return 0;
    if (dwLength == 2)
    {
        pos <<= 2;
        pos |= pWork->bit_buff & 0x03;
        if (WasteBits(pWork, 2))
            return 0;
    }
    else
    {
        pos <<= pWork->dsize_bits;
        pos |= pWork->bit_buff & pWork->dsize_mask;
        if (WasteBits(pWork, pWork->dsize_bits))
            return 0;
    }
    return pos + 1;
}

extern int pad1_0, pad1_1, pad1_2, pad1_3, pad1_4, pad1_5, pad1_6, pad1_7, pad1_8, pad1_9, pad1_10,
    pad1_11, pad1_12, pad1_13, pad1_14, pad1_15, pad1_16, pad1_17;

int WasteBits(TDcmpStruct *pWork, unsigned long nBits)
{
    if (nBits <= pWork->extra_bits)
    {
        pWork->bit_buff >>= nBits;
        pWork->extra_bits -= nBits;
        return 0;
    }

    pWork->bit_buff >>= pWork->extra_bits;
    if (pWork->in_pos == pWork->in_bytes)
    {
        pWork->in_pos = sizeof(pWork->in_buff);
        if ((pWork->in_bytes = pWork->read_buf((char *)pWork->in_buff, &pWork->in_pos, pWork->param)) == 0)
            return 1;
        pWork->in_pos = 0;
    }

    pWork->bit_buff |= (pWork->in_buff[pWork->in_pos++] << 8);
    pWork->bit_buff >>= (nBits - pWork->extra_bits);
    pWork->extra_bits = (pWork->extra_bits - nBits) + 8;
    return 0;
}

void GenDecodeTabs(long count, unsigned char *bits, unsigned char *pCode, unsigned char *buffer2)
{
    long i;

    for (i = count - 1; i >= 0; i--)
    {
        unsigned long idx2 = 1 << bits[i];
        unsigned long idx1 = pCode[i];

        do
        {
            buffer2[idx1] = (unsigned char)i;
            idx1 += idx2;
        } while (idx1 < 0x100);
    }
}

extern int pad2_0, pad2_1, pad2_2, pad2_3, pad2_4, pad2_5, pad2_6;

void GenAscTabs(TDcmpStruct *pWork)
{
    unsigned short *pChCodeAsc;
    unsigned long acc, add;
    unsigned long count;

    for (count = 0xFF, pChCodeAsc = &explode_ChCodeAsc[0xFF]; pChCodeAsc >= explode_ChCodeAsc; pChCodeAsc--, count--)
    {
        unsigned char *pChBitsAsc = pWork->ChBitsAsc + count;

        if (*pChBitsAsc <= 8)
        {
            add = 1 << *pChBitsAsc;
            acc = *pChCodeAsc;
            do
            {
                pWork->offs2C34[acc] = (unsigned char)count;
                acc += add;
            } while (acc < 0x100);
        }
        else if (*pChCodeAsc & 0xFF)
        {
            pWork->offs2C34[*pChCodeAsc & 0xFF] = 0xFF;
            if (*pChCodeAsc & 0x3F)
            {
                *pChBitsAsc -= 4;
                add = 1 << *pChBitsAsc;
                acc = *pChCodeAsc >> 4;
                do
                {
                    pWork->offs2D34[acc] = (unsigned char)count;
                    acc += add;
                } while (acc < 0x100);
            }
            else
            {
                *pChBitsAsc -= 6;
                add = 1 << *pChBitsAsc;
                acc = *pChCodeAsc >> 6;
                do
                {
                    pWork->offs2E34[acc] = (unsigned char)count;
                    acc += add;
                } while (acc < 0x80);
            }
        }
        else
        {
            *pChBitsAsc -= 8;
            add = 1 << *pChBitsAsc;
            acc = *pChCodeAsc >> 8;
            do
            {
                pWork->offs2EB4[acc] = (unsigned char)count;
                acc += add;
            } while (acc < 0x100);
        }
    }
}

extern int pad3_0, pad3_1, pad3_2, pad3_3;

void pk_memcpy(void *dest, void *src, unsigned int count)
{
    unsigned long *s = (unsigned long *)src;
    unsigned long *d = (unsigned long *)dest;
    unsigned int n = count >> 2;

    if (n)
    {
        do
            *d++ = *s++;
        while (--n);
    }
    count &= 3;
    if (count)
    {
        unsigned char *sb = (unsigned char *)s;
        unsigned char *db = (unsigned char *)d;
        do
            *db++ = *sb++;
        while (--count);
    }
}
