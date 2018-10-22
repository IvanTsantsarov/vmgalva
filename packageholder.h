#ifndef PACKAGEHOLDER_H
#define PACKAGEHOLDER_H

#include <QByteArray>
class Package;
class Manifacture;

class PackageHolder
{
protected:
    Package* mPackage = nullptr;

public:
    PackageHolder();
    virtual ~PackageHolder(){ }

    virtual void save(QByteArray& ba);
    virtual Manifacture *load(QByteArray& ba, int& pos);

    Package* package(){ return mPackage; }
    Manifacture* manifacture();
    bool isFull(){ return nullptr != mPackage; }
    bool isEmpty(){ return nullptr == mPackage; }
    static int recordSizeMin();
};

#endif // PACKAGEHOLDER_H
