#!/bin/bash

echoerr() { echo "$@" 1>&2; }

# Check for root password argument
if [ $# == 0 ]
then
   echoerr "Usage:$0 [root password] <path to drive>"
   exit 1
fi

rootPass=$1

result=`echo $rootPass| sudo -S su`
if [ ! $result == 0 ]
then
    echoerr "Error sudo!"
    exit 2
fi


echo "Updating vmGalva..."
mountDir="/mnt/update"

# If not specified drive path - use /dev/sdc1 by default
if [ $# -ge 2 ]
then
    driveDir="/dev/sdc1"
else
    driveDir=$2
fi    

# Test drive path for existence
if [ ! -f $driveDir ] 
then
    echoerr "Drive $driveDir does not exists!"
    exit 3
fi

# If not mount dir - create one
if [ ! -d $mountDir ] 
then
    echo "Creating mount directory $mountDir"
    result=`mkdir $mountDir`
    if [ ! $result == 0 ]
    then
        echoerr "Error creating mount directory $mountDir!"
        exit 4
    fi
else
    echo "Mount directory $mountDir exists. Unmounting for sure"
    umount $mountDir #for sure
fi


updateDir=$mountDir"/vmgalva"
updateDirAll=$updateDir"/*"
updatePath=$updateDir"/vmgalva"

if [ ! -f $updatePath ] 
then
    echoerr "Update file does not exists $updatePath!"
    exit 5
fi


# Mount
echo "Mounting $driveDir to $mountDir"
result=`mount $driveDir $mountDir`
if [ ! $result == 0 ]
then
    echoerr "Error mounting $driveDir to $mountDir!"
    exit 6
fi


# Kill vmgalva process to copy update over it
killall vmgalva

result=`cp -f $updateDirAll ./`
if [ ! $result == 0 ]
then
    echoerr "Error copy $updatePath to current directory!"
    exit 7
fi

# make executable
chmod a+x vmgalva

# Reboot to load new version
reboot
