#ifndef PACKAGEHOLDER_H
#define PACKAGEHOLDER_H

#include <QByteArray>
class Package;
class Recipe;

class PackageHolder
{
protected:
    Package* mPackage = nullptr;

public:
    PackageHolder();
    virtual ~PackageHolder(){ }

    virtual void save(QByteArray& ba);
    virtual Recipe *load(QByteArray& ba, int& pos);

    Package* package(){ return mPackage; }
    Recipe* recipe();
    bool isFull(){ return nullptr != mPackage; }
    bool isEmpty(){ return nullptr == mPackage; }
    static int recordSizeMin();
};

#endif // PACKAGEHOLDER_H
