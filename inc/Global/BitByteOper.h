#ifndef COMM_GLOBAL_BITBYTEOPER_H__
#define COMM_GLOBAL_BITBYTEOPER_H__

/*
    Fourcc, BytAlign, Swap
*/
#define COMM_MAKE_FOURCC(ch0, ch1, ch2, ch3)                           \
                ((unsigned int)(unsigned char)(ch0) | ((unsigned int)(unsigned char)(ch1) << 8) |   \
                ((unsigned int)(unsigned char)(ch2) << 16) | ((unsigned int)(unsigned char)(ch3) << 24 ))

#define COMM_GET_FOURCC(fourcc,ch) (unsigned char)(fourcc>>(8*ch))
#define COMM_GET_FOURCCARG(fourcc)  COMM_GET_FOURCC(fourcc,0),COMM_GET_FOURCC(fourcc,1),COMM_GET_FOURCC(fourcc,2),COMM_GET_FOURCC(fourcc,3)
#define COMM_BYTE_ALIGN(x, align)   (((x) + (align) - 1) & ~((align) - 1))
#define COMM_BYTE_ALIGN_16B(x)   ((((x) + (1 <<  4) - 1) >>  4) <<  4)
#define COMM_BYTE_ALIGN_32B(x)   ((((x) + (1 <<  5) - 1) >>  5) <<  5)
#define COMM_BYTE_ALIGN_128B(x)  ((((x) + (1 <<  7) - 1) >>  7) <<  7)
#define COMM_BYTE_ALIGN_8KB(x)   ((((x) + (1 << 13) - 1) >> 13) << 13)

#define COMM_MAX(a,b) ((a) > (b) ? (a) : (b))
#define COMM_MIN(a,b) ((a) > (b) ? (b) : (a))
#define COMM_MAX3(a,b,c) COMM_MAX(COMM_MAX(a,b),c)
#define COMM_MIN3(a,b,c) COMM_MIN(COMM_MIN(a,b),c)

#define COMM_SWAP_I16(v) (short)((((v)>>8)  & 0xff) | (((v)&0xff) << 8))
#define COMM_SWAP_I32(v) (int)((((v)>>24) & 0xff) | (((v)>>8) & 0xff00) | (((v)&0xff00) << 8) | (((v)&0xff) << 24))
#define COMM_SWAP_U16(v) (unsigned short)((((v)>>8)  & 0xff) | (((v)&0xff) << 8))
#define COMM_SWAP_U32(v) (unsigned int)((((v)>>24) & 0xff) | (((v)>>8) & 0xff00) | (((v)&0xff00) << 8) | (((v)&0xff) << 24))

#define COMM_PUT_BYTE(_p, _b) \
    *_p++ = (unsigned char)_b; 

#define COMM_PUT_BUFFER(_p, _buf, _len) \
    memcpy(_p, _buf, _len); \
    _p += _len;

#define COMM_PUT_LE32(_p, _var) \
    *_p++ = (unsigned char)((_var)>>0);  \
    *_p++ = (unsigned char)((_var)>>8);  \
    *_p++ = (unsigned char)((_var)>>16); \
    *_p++ = (unsigned char)((_var)>>24); 

#define COMM_PUT_BE32(_p, _var) \
    *_p++ = (unsigned char)((_var)>>24);  \
    *_p++ = (unsigned char)((_var)>>16);  \
    *_p++ = (unsigned char)((_var)>>8); \
    *_p++ = (unsigned char)((_var)>>0); 


#define COMM_PUT_LE16(_p, _var) \
    *_p++ = (unsigned char)((_var)>>0);  \
    *_p++ = (unsigned char)((_var)>>8);  


#define COMM_PUT_BE16(_p, _var) \
    *_p++ = (unsigned char)((_var)>>8);  \
    *_p++ = (unsigned char)((_var)>>0);  


#define COMM_RB32(x)                                 \
    (((unsigned int)((const unsigned char*)(x))[0] << 24) |     \
               (((const unsigned char*)(x))[1] << 16) |    \
               (((const unsigned char*)(x))[2] <<  8) |    \
                ((const unsigned char*)(x))[3])


#define COMM_MKTAG(a,b,c,d) ((a) | ((b) << 8) | ((c) << 16) | ((unsigned)(d) << 24))
#define COMM_MKBETAG(a,b,c,d) ((d) | ((c) << 8) | ((b) << 16) | ((unsigned)(a) << 24))


/*
*  unsigned char arry => unsigned int / unsigned long long
*/

#define COMM_CAST_UINT(b) (((unsigned int)((unsigned char)(b)))&0xFF)
#define COMM_CAST_ULONGLONG(b) (((unsigned long long)((unsigned char)(b)))&0xFF)

#define COMM_4BYTE_TO_UINT(b0, b1, b2, b3) ( COMM_CAST_UINT(b0) | (COMM_CAST_UINT(b1) << 8) | ( COMM_CAST_UINT(b2) << 16) | (COMM_CAST_UINT(b3) << 24 ))
#define COMM_1BYTE_TO_UINT(b0)     COMM_4BYTE_TO_UINT(b0, 0, 0, 0)
#define COMM_2BYTE_TO_UINT(b0, b1) COMM_4BYTE_TO_UINT(b0, b1, 0, 0)

#define COMM_1BYTE_TO_UINT_REVERSE(b0)     COMM_4BYTE_TO_UINT(0, 0, 0, b0)
#define COMM_2BYTE_TO_UINT_REVERSE(b0, b1) COMM_4BYTE_TO_UINT(0, 0, b1, b0)
#define COMM_4BYTE_TO_UINT_REVERSE(b0, b1, b2, b3) COMM_4BYTE_TO_UINT(b3, b2, b1, b0)

#if 0
inline static unsigned long long COMM_8BYTE_TO_ULONGLONG(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3,
    unsigned char b4, unsigned char b5, unsigned char b6, unsigned char b7) {

    return ((COMM_CAST_ULONGLONG(b0) << 0) | (COMM_CAST_ULONGLONG(b1) << 8) | (COMM_CAST_ULONGLONG(b2) << 16) | (COMM_CAST_ULONGLONG(b3) << 24)  \
        (COMM_CAST_ULONGLONG(b4) << 32) | (COMM_CAST_ULONGLONG(b5) << 40) | (COMM_CAST_ULONGLONG(b6) << 48) | (COMM_CAST_ULONGLONG(b7) << 56))
}
#endif

#define COMM_8BYTE_TO_ULONGLONG(b0, b1, b2, b3, b4, b5, b6, b7)  \
       ((  COMM_CAST_ULONGLONG(b0) << 0) | (COMM_CAST_ULONGLONG(b1) << 8) | ( COMM_CAST_ULONGLONG(b2) << 16) | (COMM_CAST_ULONGLONG(b3) << 24 )  \
        | (COMM_CAST_ULONGLONG(b4) << 32)| (COMM_CAST_ULONGLONG(b5) << 40)| ( COMM_CAST_ULONGLONG(b6) << 48) | (COMM_CAST_ULONGLONG(b7) << 56 ))

#define COMM_1BYTE_TO_ULONGLONG(b0)              COMM_8BYTE_TO_ULONGLONG(b0, 0, 0, 0, 0, 0, 0, 0)
#define COMM_2BYTE_TO_ULONGLONG(b0, b1)          COMM_8BYTE_TO_ULONGLONG(b0, b1, 0, 0, 0, 0, 0, 0)
#define COMM_4BYTE_TO_ULONGLONG(b0, b1, b2, b3)  COMM_8BYTE_TO_ULONGLONG(b0, b1, b2, b3, 0, 0, 0, 0)

#define COMM_1BYTE_TO_ULONGLONG_REVERSE(b0)                             COMM_8BYTE_TO_ULONGLONG(0, 0, 0, 0, 0, 0, 0, b0)
#define COMM_2BYTE_TO_ULONGLONG_REVERSE(b0, b1)                         COMM_8BYTE_TO_ULONGLONG(0, 0, 0, 0, 0, 0, b1, b0)
#define COMM_4BYTE_TO_ULONGLONG_REVERSE(b0, b1, b2, b3)                 COMM_8BYTE_TO_ULONGLONG(0, 0, 0, 0, b3, b2, b1, b0) 
#define COMM_8BYTE_TO_ULONGLONG_REVERSE(b0, b1, b2, b3, b4, b5, b6, b7) COMM_8BYTE_TO_ULONGLONG(b7, b6, b5, b4, b3, b2, b1, b0) 

static inline unsigned long long COMM_BYTEARRAY_TO_ULONGLONG(const unsigned char* darr, int arrCount) {

    //unsigned long long llvalue = 0;
    unsigned char b[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int i;
    for (i = 0; i < arrCount; i++) {
        b[i] = darr[i];
    }
    return COMM_8BYTE_TO_ULONGLONG(b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
}

static inline unsigned long long COMM_BYTEARRAY_TO_ULONGLONG_REVERSE(const unsigned char* darr, int arrCount) {

    //unsigned long long llvalue = 0;
    unsigned char b[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int i, j;
    for (i = arrCount-1, j =0 ; i >= 0; i--, j++) {
        b[j] = darr[i];
    }
    return COMM_8BYTE_TO_ULONGLONG(b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
}


#endif


