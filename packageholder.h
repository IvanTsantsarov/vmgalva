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

    inline Package* package(){ return mPackage; }
    Recipe* recipe();
    inline bool isFull(){ return nullptr != mPackage; }
    inline bool isEmpty(){ return nullptr == mPackage; }
    static int recordSizeMin();
    virtual void retranslate() = 0;
};

#endif // PACKAGEHOLDER_H
