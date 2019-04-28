#include "packageholder.h"
#include "package.h"
#include "recipe.h"
#include "macros.h"

PackageHolder::PackageHolder()
{

}

void PackageHolder::save(QByteArray &ba)
{
    quint8 is;
    is = static_cast<quint8>(isFull());
    BYTE_ARRAY_APPEND(ba, is);

    if( is && mPackage->recipe() )
        is = 1;
    else
        is = 0;
    BYTE_ARRAY_APPEND(ba, is);

    if( is )
        recipe()->save(ba);
}

Recipe* PackageHolder::load(QByteArray &ba, int &pos)
{
    quint8 isPackage, isManif;
    BYTE_ARRAY_READ(ba, isPackage, pos);
    BYTE_ARRAY_READ(ba, isManif, pos);

    if( !isPackage )
        return nullptr;

    Recipe* m = new Recipe();
    if( isManif)
        m->load(ba, pos);
    return m;
}

Recipe *PackageHolder::recipe()
{
    if( nullptr == mPackage )
        return nullptr;
    return mPackage->recipe();
}

int PackageHolder::recordSizeMin()
{
    return 2;
}
