#include "mod_s3m.h"

__BYTE__ * S3M_getHeaderOrderList(s3m_t * s3m){

    return (__POINTER__)s3m+sizeof(s3m_t);
}

__WORD__ * S3M_getHeaderPtrInstruments(s3m_t * s3m){

    return (__WORD__ *)((__POINTER__)s3m+sizeof(s3m_t)+s3m->orderCount*sizeof(__BYTE__));
}

__WORD__ * S3M_getHeaderPtrPatterns(s3m_t * s3m){

    return (__WORD__ *)((__POINTER__)s3m+sizeof(s3m_t)+s3m->orderCount*sizeof(__BYTE__)+s3m->instrumentCount*sizeof(__WORD__));
}

__BYTE__ * S3M_getHeaderDefaultPanning(s3m_t * s3m){

    return (__POINTER__)s3m+sizeof(s3m_t)+s3m->orderCount*sizeof(__BYTE__)+s3m->instrumentCount*sizeof(__WORD__)+s3m->patternPtrCount*sizeof(__WORD__);
}

s3m_instrument_t * S3M_getInstrument(s3m_t * s3m, int instrument_index){

    return (s3m_instrument_t *)((__POINTER__)s3m+(S3M_getHeaderPtrInstruments(s3m)[instrument_index]<<4));
}

s3m_pattern_t * S3M_getPattern(s3m_t * s3m, int pattern_index){

    return (s3m_pattern_t *)((__POINTER__)s3m+(S3M_getHeaderPtrPatterns(s3m)[pattern_index]<<4));
}

__POINTER__ S3M_getInstrumentSampleData(s3m_t * s3m, int instrument_index){

    s3m_instrument_t * instrument = S3M_getInstrument(s3m, instrument_index);

    return (__POINTER__)s3m+(((instrument->pcm.ptrDataH<<0x10)|instrument->pcm.ptrDataL)<<4);
}
