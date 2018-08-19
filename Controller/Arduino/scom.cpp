#include "scom.h"

SCom::SCom(int bufferSize, uint8_t *header, int len) :
    mBufferSize(bufferSize)
{
    if( bufferSize )
        mBuffer = new uint8_t[bufferSize];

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
                mBufferIndex = 0;
                mHeaderIndex = 0;
                mFooterIndex = 0;
                return true;
            }
        }
    }

    return false;
}
