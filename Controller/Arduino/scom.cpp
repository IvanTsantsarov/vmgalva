#include "scom.h"

#ifdef __PC__
    #include <assert.h>
#endif


SCom::SCom(int bufferSize, uint8_t *header, int len) :
    mBufferSize(bufferSize)
{
    // one byte more for string end
    if( bufferSize )
        mBuffer = new uint8_t[bufferSize + 1];

    for( int i = 0; i < bufferSize+1; i ++)
        mBuffer[i] = 0;

    mHeader = header;
    mHeaderLen = len;
}

SCom::SCom(uint8_t *footer, uint8_t footerLen, int bufferSize) :
    mBufferSize(bufferSize)
{
    if( bufferSize )
        mBuffer = new uint8_t[bufferSize];

    mFooter = footer;
    mFooterLen = footerLen;
}



SCom::~SCom()
{
    delete [] mBuffer;
}


bool SCom::update()
{

    while(available() )
    {
        const char ch = recieveChar();

        // handle free buffer
        if(mFreeBuffer)
        {
            if( mFreeBufferIndex >= mFreeBufferLen )
                freeBufferRelease();
            else
            {
                mFreeBuffer[mFreeBufferIndex++] = ch;
                if(mFreeBufferIndex >= mFreeBufferLen)
                    return true;
                continue;
            }
        }


        // if header available
        if( mHeader && (mHeaderIndex < mHeaderLen) )
        {
            if( ch != mHeader[mHeaderIndex])
            {
                mHeaderIndex = 0;
                continue;
            }

            mHeaderIndex ++;
        }

        // if footer available
        if( mFooter && (mFooterIndex < mFooterLen) )
        {
            if( ch == mFooter[mFooterIndex])
            {
                mFooterIndex ++;
                if( mFooterIndex >= mFooterLen)
                {
                    mBuffer[mBufferIndex] = 0; // string ending protection
                    mBufferLen = mBufferIndex;
                    mFooterIndex = 0;
                    mBufferIndex = 0;
                    return true;
                }
            }else
                mFooterIndex = 0;
        }


        // 3 types of protocols supported:
        // 1. With header
        // 2. with footer
        // 3. With max lengts (no header or footer)
        if( mHeader || (mFooter && !mFooterIndex) || (!mHeader && !mFooter) )
        {
            mBuffer[mBufferIndex++] = ch;
            if( mBufferIndex >= mBufferSize )
            {
                mBuffer[mBufferIndex] = 0; // string ending protection
                mBufferIndex = 0;
                mHeaderIndex = 0;
                mFooterIndex = 0;
                return true;
            }
        }

        // overflow protection
        if( mBufferIndex >= mBufferSize )
        {
            mBuffer[mBufferSize] = 0;// string ending protection
            break;
        }
    }

    return false;
}

bool SCom::updateSimple()
{
    mBufferIndex = 0;
    mBufferLen = 0;
    mBufferIndex = 0;
    while(available() && mBufferLen < (mBufferSize-1) ) {
        mBuffer[mBufferLen++] = recieveChar();
    }

    mBuffer[mBufferLen] = 0;

    return mBufferLen > 0;
}


uint32_t SCom::parseNumber(int byteIndex, int len)
{
#ifdef __PC__
    assert( (byteIndex + len) < bufferLen() );
#endif

    uint32_t mul = 1;
    uint32_t result = 0;
    for( int i = len; i; i --)
    {
        result += mul * (uint32_t)fromASCII(byteIndex + i - 1);
        mul *= (uint32_t) 10ul;
    }

    return result;
}

void SCom::freeBufferRelease()
{
    if( nullptr != mFreeBuffer )
    {
        delete [] mFreeBuffer;
        mFreeBuffer = nullptr;
        mFreeBufferLen = 0;
        mFreeBufferIndex = 0;
    }
}

void SCom::inject(const char *txt, bool isReplace)
{
    int i = 0;
    mBufferLen = mBufferSize - 1;

    if(isReplace) {
        mBufferIndex = 0;
    }

    while( txt[i] && (mBufferIndex < mBufferLen) ) {
        mBuffer[mBufferIndex++] = txt[i++];
    }

    mBuffer[mBufferIndex] = 0;
}


void SCom::freeBufferInit(uint16_t len)
{
    freeBufferRelease();

    mFreeBufferIndex = 0;
    mFreeBufferLen = len;
    mFreeBuffer = new uint8_t[mFreeBufferLen];
    for( int i = 0; i < mFreeBufferLen; i ++ )
        mFreeBuffer[0] = 0;
}


void SCom::clear()
{
    for( int i = 0; i < mBufferSize; i ++)
        mBuffer[i] = 0;

    mBufferLen = mBufferIndex = mHeaderLen = mHeaderIndex = mFooterLen = mFooterIndex = 0;
}


String SCom::toString()
{
    String result;
    bool isHex = false;
    for( int i = 0; i < mBufferSize; i ++) {
        char ch = mBuffer[i];

        if( !ch){
            break;
        }

        if( ch < 32 || ch > 126 ) {
            isHex = true;
        }
    }


    for( int i = 0; i < mBufferSize; i ++) {
        char ch = mBuffer[i];

        if( !ch){
            break;
        }

        if( isHex ) {
            result += String(F("0x")) + String(ch, HEX);
        }else {
            result += ch;
        }
    }

    return result;
}
