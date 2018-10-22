#include "packageholder.h"
#include "package.h"
#include "manifacture.h"
#include "macros.h"

PackageHolder::PackageHolder()
{

}

void PackageHolder::save(QByteArray &ba)
{
    quint8 is;
    is = static_cast<quint8>(isFull());
    BYTE_ARRAY_APPEND(ba, is);

    if( is && manifacture() && manifacture()->isValid() )
        is = 1;
    else
        is = 0;
    BYTE_ARRAY_APPEND(ba, is);

    if( is )
        manifacture()->save(ba);
}

Manifacture* PackageHolder::load(QByteArray &ba, int &pos)
{
    quint8 isPackage, isManif;
    BYTE_ARRAY_READ(ba, isPackage, pos);
    BYTE_ARRAY_READ(ba, isManif, pos);

    if( !isPackage )
        return nullptr;

    if( !isManif )
        return nullptr;

    Manifacture* m = new Manifacture();
    m->load(ba, pos);
    return m;
}

Manifacture *PackageHolder::manifacture()
{
    if( nullptr == mPackage )
        return nullptr;
    return mPackage->manifacture();
}

int PackageHolder::recordSizeMin()
{
    return 2;
}
