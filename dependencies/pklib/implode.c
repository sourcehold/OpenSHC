/*****************************************************************************/
/* implode.c                                                                 */
/*---------------------------------------------------------------------------*/
/* PKWARE Data Compression Library 1.11 for Win32, as Stronghold Crusader    */
/* links it, rewritten so that Visual C++ 2.0 (cl 9.00, /O2) gives the       */
/* original's code (see dependencies/recreated/README.md).                   */
/* Based on pklib, Copyright (c) Ladislav Zezula 2003 (MIT, LICENSE.txt).    */
/*****************************************************************************/

#include "pklib.h"

/* Visual C++ 2.0 picks registers, operand order and the stack layout partly */
/* by how many symbols the file has declared before a function. The padN_*   */
/* externs are never defined or used; they put each function at the count   */
/* that gives the original's code.                                           */

void WriteCmpData(TCmpStruct *pWork);
int FindRep(TCmpStruct *pWork, unsigned char *input_data);
void OutputBits(TCmpStruct *pWork, unsigned int nbits, unsigned long bit_buff);
void pk_memset(void *dest, unsigned char c, unsigned int count);
void FlushBuf(TCmpStruct *pWork);
void SortBuffer(TCmpStruct *pWork, unsigned char *buffer_begin, unsigned char *buffer_end);
void implode_memcpy(void *dest, void *src, unsigned int count);

unsigned char implode_DistBits[0x40] =
{
    0x02, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06,
    0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08
};
unsigned char implode_DistCode[0x40] =
{
    0x03, 0x0D, 0x05, 0x19, 0x09, 0x11, 0x01, 0x3E, 0x1E, 0x2E, 0x0E, 0x36, 0x16, 0x26, 0x06, 0x3A,
    0x1A, 0x2A, 0x0A, 0x32, 0x12, 0x22, 0x42, 0x02, 0x7C, 0x3C, 0x5C, 0x1C, 0x6C, 0x2C, 0x4C, 0x0C,
    0x74, 0x34, 0x54, 0x14, 0x64, 0x24, 0x44, 0x04, 0x78, 0x38, 0x58, 0x18, 0x68, 0x28, 0x48, 0x08,
    0xF0, 0x70, 0xB0, 0x30, 0xD0, 0x50, 0x90, 0x10, 0xE0, 0x60, 0xA0, 0x20, 0xC0, 0x40, 0x80, 0x00
};
unsigned char implode_ExLenBits[0x10] =
{
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
};
unsigned char implode_LenBits[0x10] =
{
    0x03, 0x02, 0x03, 0x03, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x07, 0x07
};
unsigned char implode_LenCode[0x10] =
{
    0x05, 0x03, 0x01, 0x06, 0x0A, 0x02, 0x0C, 0x14, 0x04, 0x18, 0x08, 0x30, 0x10, 0x20, 0x40, 0x00
};
unsigned char implode_ChBitsAsc[0x100] =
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
unsigned short implode_ChCodeAsc[0x100] =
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
                          "Copyright 1989-1995 PKWARE Inc.  All Rights Reserved\r\n"
                          "Patent No. 5,051,745\r\n"
                          "PKWARE Data Compression Library Reg. U.S. Pat. and Tm. Off.\r\n"
                          "Version 1.11";

extern int pad0_0, pad0_1, pad0_2, pad0_3, pad0_4, pad0_5, pad0_6, pad0_7, pad0_8, pad0_9;

unsigned int PKEXPORT implode(
    unsigned int (*read_buf)(char *buf, unsigned int *size, void *param),
    void (*write_buf)(char *buf, unsigned int *size, void *param),
    char *work_buf,
    void *param,
    unsigned int *type,
    unsigned int *dsize)
{
    TCmpStruct *pWork = (TCmpStruct *)work_buf;
    unsigned int nCount;
    unsigned int j;
    unsigned int i;
    unsigned int nCount2;
    unsigned short code;

    pWork->read_buf = read_buf;
    pWork->write_buf = write_buf;
    pWork->dsize_bytes = *dsize;
    pWork->ctype = *type;
    pWork->param = param;
    pWork->dsize_bits = 4;
    pWork->dsize_mask = 0x0F;

    switch (*dsize)
    {
    case CMP_IMPLODE_DICT_SIZE3:
        pWork->dsize_bits++;
        pWork->dsize_mask |= 0x20;
    case CMP_IMPLODE_DICT_SIZE2:
        pWork->dsize_bits++;
        pWork->dsize_mask |= 0x10;
    case CMP_IMPLODE_DICT_SIZE1:
        break;
    default:
        return CMP_INVALID_DICTSIZE;
    }

    switch (*type)
    {
    case CMP_BINARY:
        for (nCount = 0; nCount < 0x100; nCount++)
        {
            pWork->nChBits[nCount] = 9;
            pWork->nChCodes[nCount] = (unsigned short)(nCount * 2);
        }
        break;

    case CMP_ASCII:
        for (nCount = 0; nCount < 0x100; nCount++)
        {
            pWork->nChBits[nCount] = (unsigned char)(implode_ChBitsAsc[nCount] + 1);
            pWork->nChCodes[nCount] = (unsigned short)(implode_ChCodeAsc[nCount] * 2);
        }
        break;

    default:
        return CMP_INVALID_MODE;
    }

    for (i = 0; i < 0x10; i++)
    {
        for (nCount2 = 0; nCount2 < (unsigned int)(1 << implode_ExLenBits[i]); nCount2++, nCount++)
        {
            pWork->nChBits[nCount] = (unsigned char)(implode_LenBits[i] + implode_ExLenBits[i] + 1);
            pWork->nChCodes[nCount] = (unsigned short)((nCount2 << (implode_LenBits[i] + 1)) | ((implode_LenCode[i] & 0xFFFF00FF) * 2) | 1);
        }
    }

    implode_memcpy(pWork->dist_codes, implode_DistCode, sizeof(implode_DistCode));
    implode_memcpy(pWork->dist_bits, implode_DistBits, sizeof(implode_DistBits));
    WriteCmpData(pWork);
    return CMP_NO_ERROR;
}

extern int pad1_0, pad1_1, pad1_2, pad1_3, pad1_4, pad1_5, pad1_6, pad1_7, pad1_8, pad1_9, pad1_10, pad1_11;

void WriteCmpData(TCmpStruct *pWork)
{
    unsigned int phase = 0;
    unsigned int nBytesToRead;
    unsigned int rep_length;
    unsigned int total_loaded;
    unsigned int bytes_to_load;
    unsigned int save_rep_length;
    unsigned int input_data_ended = 0;
    unsigned int bytes_loaded;
    unsigned char *input_data = pWork->work_buff + pWork->dsize_bytes + 0x204;
    unsigned int save_distance;
    unsigned char *input_data_end;

    pWork->out_buff[0] = (char)pWork->ctype;
    pWork->out_buff[1] = (char)pWork->dsize_bits;
    pWork->out_bytes = 2;
    pk_memset(&pWork->out_buff[2], 0, sizeof(pWork->out_buff) - 2);
    pWork->out_bits = 0;

    do
    {
        nBytesToRead = 0x1000;
        total_loaded = 0;
        do
        {
            bytes_to_load = nBytesToRead;
            bytes_loaded = pWork->read_buf((char *)pWork->work_buff + pWork->dsize_bytes + 0x204 + total_loaded,
                                           &bytes_to_load, pWork->param);
            if (bytes_loaded == 0)
            {
                if (total_loaded == 0 && phase == 0)
                    goto __Exit;
                input_data_ended = 1;
                break;
            }
            total_loaded += bytes_loaded;
            nBytesToRead -= bytes_loaded;
        } while (nBytesToRead != 0);

        input_data_end = pWork->work_buff + total_loaded + pWork->dsize_bytes;
        if (input_data_ended)
            input_data_end += 0x204;

        switch (phase)
        {
        case 0:
            SortBuffer(pWork, input_data, input_data_end + 1);
            phase++;
            if (pWork->dsize_bytes != 0x1000)
                phase++;
            break;

        case 1:
            SortBuffer(pWork, input_data - pWork->dsize_bytes + 0x204, input_data_end + 1);
            phase++;
            break;

        default:
            SortBuffer(pWork, input_data - pWork->dsize_bytes, input_data_end + 1);
            break;
        }

        while (input_data_end > input_data)
        {
            rep_length = FindRep(pWork, input_data);
            while (rep_length != 0)
            {
                if (rep_length == 2 && pWork->distance >= 0x100)
                    break;

                if (input_data_ended && input_data + rep_length > input_data_end)
                {
                    rep_length = input_data_end - input_data;
                    if (rep_length < 2)
                        break;
                    if (rep_length == 2 && pWork->distance >= 0x100)
                    {
                        OutputBits(pWork, pWork->nChBits[*input_data], pWork->nChCodes[*input_data]);
                        input_data++;
                        goto __Next;
                    }
                    goto __FlushRepetition;
                }

                if (rep_length >= 8 || input_data + 1 >= input_data_end)
                    goto __FlushRepetition;

                save_rep_length = rep_length;
                save_distance = pWork->distance;
                rep_length = FindRep(pWork, input_data + 1);

                if (save_rep_length < rep_length)
                {
                    if (save_rep_length + 1 < rep_length || save_distance > 0x80)
                    {
                        OutputBits(pWork, pWork->nChBits[*input_data], pWork->nChCodes[*input_data]);
                        input_data++;
                        continue;
                    }
                }

                rep_length = save_rep_length;
                pWork->distance = save_distance;

            __FlushRepetition:
                OutputBits(pWork, pWork->nChBits[rep_length + 0xFE], pWork->nChCodes[rep_length + 0xFE]);
                if (rep_length == 2)
                {
                    OutputBits(pWork, pWork->dist_bits[pWork->distance >> 2], pWork->dist_codes[pWork->distance >> 2]);
                    OutputBits(pWork, 2, pWork->distance & 3);
                }
                else
                {
                    OutputBits(pWork, pWork->dist_bits[pWork->distance >> pWork->dsize_bits],
                               pWork->dist_codes[pWork->distance >> pWork->dsize_bits]);
                    OutputBits(pWork, pWork->dsize_bits, pWork->dsize_mask & pWork->distance);
                }
                input_data += rep_length;
                goto __Next;
            }

            OutputBits(pWork, pWork->nChBits[*input_data], pWork->nChCodes[*input_data]);
            input_data++;
        __Next:;
        }

        if (input_data_ended == 0)
        {
            implode_memcpy(pWork->work_buff, pWork->work_buff + 0x1000, pWork->dsize_bytes + 0x204);
            input_data -= 0x1000;
        }
    } while (input_data_ended == 0);

    OutputBits(pWork, pWork->nChBits[0x305], pWork->nChCodes[0x305]);
    if (pWork->out_bits != 0)
        pWork->out_bytes++;
    pWork->write_buf(pWork->out_buff, &pWork->out_bytes, pWork->param);
    return;

__Exit:
    OutputBits(pWork, pWork->nChBits[0x305], pWork->nChCodes[0x305]);
    if (pWork->out_bits != 0)
        pWork->out_bytes++;
    pWork->write_buf(pWork->out_buff, &pWork->out_bytes, pWork->param);
}

extern int pad2_0, pad2_1, pad2_2, pad2_3, pad2_4, pad2_5, pad2_6, pad2_7, pad2_8, pad2_9, pad2_10, pad2_11, pad2_12,
    pad2_13, pad2_14, pad2_15, pad2_16, pad2_17, pad2_18, pad2_19, pad2_20, pad2_21, pad2_22, pad2_23, pad2_24,
    pad2_25, pad2_26, pad2_27, pad2_28;

int FindRep(TCmpStruct *pWork, unsigned char *input_data)
{
    int rep_length = 1;
    int equal_byte_count;
    unsigned char *prev_rep_end;
    int rep_length2;
    unsigned char *prev_repetition;
    int hash;
    short offs_in_rep;
    unsigned char *repetition_limit;
    unsigned char *next_repetition;
    unsigned char *input_data_ptr;
    unsigned int min_phash_offs;
    unsigned int phash_offs_index;
    short di_val;

    hash = input_data[0] * 4 + input_data[1] * 5;
    phash_offs_index = pWork->phash_to_index[hash];
    min_phash_offs = input_data - pWork->dsize_bytes - pWork->work_buff + 1;
    if (pWork->phash_offs[phash_offs_index] < min_phash_offs)
    {
        do
            phash_offs_index++;
        while (pWork->phash_offs[phash_offs_index] < min_phash_offs);
        pWork->phash_to_index[hash] = (unsigned short)phash_offs_index;
    }

    repetition_limit = input_data - 1;
    prev_repetition = pWork->work_buff + pWork->phash_offs[phash_offs_index];
    if (prev_repetition >= repetition_limit)
        return 0;

    input_data_ptr = input_data;
    do
    {
        if (prev_repetition[rep_length - 1] == input_data_ptr[rep_length - 1] && *prev_repetition == *input_data_ptr)
        {
            prev_repetition++;
            input_data_ptr++;
            equal_byte_count = 2;
            do
            {
                prev_repetition++;
                input_data_ptr++;
                if (*prev_repetition != *input_data_ptr)
                    break;
                equal_byte_count++;
            } while (equal_byte_count < 0x204);

            input_data_ptr = input_data;
            if (equal_byte_count >= rep_length)
            {
                pWork->distance = input_data_ptr - prev_repetition + equal_byte_count - 1;
                rep_length = equal_byte_count;
                if (rep_length > 10)
                    goto __Found;
            }
        }
        phash_offs_index++;
        prev_repetition = pWork->work_buff + pWork->phash_offs[phash_offs_index];
    } while (prev_repetition < repetition_limit);

    if (rep_length < 2)
        rep_length = 0;
    return rep_length;

__Found:
    if (equal_byte_count == 0x204)
    {
        pWork->distance--;
        return equal_byte_count;
    }

    if (pWork->work_buff + pWork->phash_offs[phash_offs_index + 1] >= repetition_limit)
        return rep_length;

    di_val = 0;
    pWork->offs09BC[0] = 0xFFFF;
    offs_in_rep = 1;
    pWork->offs09BC[1] = di_val;
    do
    {
        if (input_data[offs_in_rep] != input_data[di_val])
        {
            di_val = pWork->offs09BC[di_val];
            if (di_val != -1)
                continue;
        }
        offs_in_rep++;
        di_val++;
        pWork->offs09BC[offs_in_rep] = di_val;
    } while (offs_in_rep < rep_length);

    rep_length2 = rep_length;
    prev_rep_end = pWork->work_buff + pWork->phash_offs[phash_offs_index] + rep_length;

    for (;;)
    {
        rep_length2 = (short)pWork->offs09BC[rep_length2];
        if (rep_length2 == -1)
            rep_length2 = 0;

        do
        {
            phash_offs_index++;
            next_repetition = pWork->work_buff + pWork->phash_offs[phash_offs_index];
            if (next_repetition >= repetition_limit)
                return rep_length;
        } while (next_repetition + rep_length2 < prev_rep_end);

        if (next_repetition[rep_length - 2] == input_data[rep_length - 2])
        {
            if (next_repetition + rep_length2 != prev_rep_end)
            {
                rep_length2 = 0;
                prev_rep_end = next_repetition;
            }
        }
        else
        {
            do
            {
                phash_offs_index++;
                next_repetition = pWork->work_buff + pWork->phash_offs[phash_offs_index];
                if (next_repetition >= repetition_limit)
                    return rep_length;
            } while (next_repetition[rep_length - 2] != input_data[rep_length - 2]
                     || *input_data != *next_repetition);

            rep_length2 = 2;
            prev_rep_end = next_repetition + 2;
        }

        while (input_data[rep_length2] == *prev_rep_end)
        {
            if (++rep_length2 >= 0x204)
                break;
            prev_rep_end++;
        }

        if (rep_length2 >= rep_length)
        {
            pWork->distance = input_data - next_repetition - 1;
            if (rep_length2 > rep_length)
            {
                if (rep_length2 == 0x204)
                    return rep_length2;
                rep_length = rep_length2;
                do
                {
                    if (input_data[offs_in_rep] != input_data[di_val])
                    {
                        di_val = pWork->offs09BC[di_val];
                        if (di_val != -1)
                            continue;
                    }
                    offs_in_rep++;
                    di_val++;
                    pWork->offs09BC[offs_in_rep] = di_val;
                } while (offs_in_rep < rep_length2);
            }
        }
    }
}

extern int pad3_0, pad3_1, pad3_2, pad3_3, pad3_4, pad3_5, pad3_6, pad3_7, pad3_8, pad3_9, pad3_10, pad3_11, pad3_12,
    pad3_13, pad3_14, pad3_15, pad3_16, pad3_17, pad3_18, pad3_19, pad3_20, pad3_21, pad3_22, pad3_23, pad3_24,
    pad3_25, pad3_26, pad3_27;

void OutputBits(TCmpStruct *pWork, unsigned int nbits, unsigned long bit_buff)
{
    unsigned int out_bits;

    if (nbits > 8)
    {
        OutputBits(pWork, 8, bit_buff);
        bit_buff >>= 8;
        nbits -= 8;
    }

    out_bits = pWork->out_bits;
    pWork->out_buff[pWork->out_bytes] |= (unsigned char)(bit_buff << out_bits);
    pWork->out_bits = out_bits + nbits;

    if (pWork->out_bits > 8)
    {
        pWork->out_bytes++;
        bit_buff >>= (8 - out_bits);
        pWork->out_buff[pWork->out_bytes] = (unsigned char)bit_buff;
        pWork->out_bits &= 7;
    }
    else
    {
        pWork->out_bits &= 7;
        if (pWork->out_bits == 0)
            pWork->out_bytes++;
    }

    if (pWork->out_bytes >= 0x800)
        FlushBuf(pWork);
}

extern int pad4_0, pad4_1, pad4_2, pad4_3, pad4_4, pad4_5, pad4_6, pad4_7, pad4_8, pad4_9, pad4_10, pad4_11, pad4_12,
    pad4_13, pad4_14, pad4_15, pad4_16, pad4_17, pad4_18, pad4_19;

/* explode.c has the same function: the game's link folds the two and keeps one of them */
void implode_memcpy(void *dest, void *src, unsigned int count)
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

void pk_memset(void *dest, unsigned char c, unsigned int count)
{
    unsigned char *d = (unsigned char *)dest;
    unsigned int n = count >> 2;
    unsigned long fill = ((unsigned long)c << 24) | ((unsigned long)c << 16) | ((unsigned long)c << 8) | c;

    if (n)
    {
        do
        {
            *(unsigned long *)d = fill;
            d += 4;
        } while (--n);
    }
    count &= 3;
    if (count)
    {
        do
            *d++ = c;
        while (--count);
    }
}

void FlushBuf(TCmpStruct *pWork)
{
    unsigned char save_ch1;
    unsigned char save_ch2;
    unsigned int size = 0x800;

    pWork->write_buf(pWork->out_buff, &size, pWork->param);

    save_ch2 = pWork->out_buff[pWork->out_bytes];
    save_ch1 = pWork->out_buff[0x800];
    pWork->out_bytes -= 0x800;

    pk_memset(pWork->out_buff, 0, sizeof(pWork->out_buff));

    if (pWork->out_bytes != 0)
        pWork->out_buff[0] = save_ch1;
    if (pWork->out_bits != 0)
        pWork->out_buff[pWork->out_bytes] = save_ch2;
}

void SortBuffer(TCmpStruct *pWork, unsigned char *buffer_begin, unsigned char *buffer_end)
{
    unsigned short *phash_to_index;
    unsigned char *buffer_ptr;
    unsigned short total_sum = 0;
    unsigned long *pdw;

    pdw = (unsigned long *)pWork->phash_to_index;
    do
        *pdw++ = 0;
    while (pdw < (unsigned long *)&pWork->phash_to_index_end);

    buffer_ptr = buffer_begin;
    do
    {
        pWork->phash_to_index[buffer_ptr[0] * 4 + buffer_ptr[1] * 5]++;
        buffer_ptr++;
    } while (buffer_ptr < buffer_end);

    phash_to_index = pWork->phash_to_index;
    do
    {
        total_sum += *phash_to_index;
        *phash_to_index++ = total_sum;
    } while (phash_to_index < &pWork->phash_to_index_end);

    buffer_ptr = buffer_end;
    buffer_ptr--;
    do
    {
        phash_to_index = &pWork->phash_to_index[buffer_ptr[0] * 4 + buffer_ptr[1] * 5];
        pWork->phash_offs[--*phash_to_index] = (unsigned short)(buffer_ptr - pWork->work_buff);
        buffer_ptr--;
    } while (buffer_ptr >= buffer_begin);
}
