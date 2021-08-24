#!/bin/bash

echo 'Making dirs...'

name='vmgalva'
srcDir="../../build-vmGalva-Desktop-Release/"
dstBinDir="/usr/local/bin/"

# Test drive path for existence (-b is for block device)
if [ ! -d $srcDir ]
then
    echo "Dir $srcDir does not exists! Build in Release mode!"
    exit 1
fi

versionPath=$srcDir"/version"

# Check version file
if [ ! -f $versionPath ]
then
    echo "Version file does not exists - run vmgalva in Release mode to create version file!"
    exit 2
fi


# Read version from version file
version=$(<$versionPath)
dstDir=$name$version

# If already existing with the same name
if [ -d $dstDir ]
then
    echo 'Dir $dstDir already exists! Build new version and start vmgalva to create version file!'
    exit 3
fi


mkdir -p $dstDir$dstBinDir
mkdir $dstDir'/DEBIAN'


echo 'Copying from release build...'
cp -f $srcDir"/vmgalva" $dstDir$dstBinDir


cd $dstDir"/DEBIAN"
controlFile="control"

touch $controlFile

echo "Package: vmGalva" > $controlFile
echo "Version: $version" >> $controlFile
echo "Architecture: amd64" >> $controlFile
echo "Maintainer: VoidMain <tsantsarov.ivan@gmail.com>" >> $controlFile
echo "Description: Software for automation of the glavanisation process." >> $controlFile

cd ..
cd ..

dpkg-deb --build --root-owner-group $dstDir
