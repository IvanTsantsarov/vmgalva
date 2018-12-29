#!/bin/bash
echoerr() { echo "$@" 1>&2; }

# Check for root password argument
if [ $# == 0 ]
then
   echoerr "Usage:$0 [root password] <path to drive>"
   exit 1
fi

rootPass=$1

echo "Updating vmGalva..."
mountDir="/mnt/update"

# If not specified drive path - use /dev/sdc1 by default
if [ $# -ge 2 ]
then
    driveDir=$2
else
    # pick last block device
    driveDir="/dev/"`lsblk -o KNAME | tail -1`
fi    

# Test drive path for existence (-b is for block device)
if [ ! -b $driveDir ]
then
    echoerr "Drive $driveDir does not exists!"
    exit 2
fi

# If not mount dir - create one
if [ ! -d $mountDir ] 
then
    echo "Creating mount directory $mountDir"
    result=`mkdir $mountDir`
    if [ ! $result == 0 ]
    then
        echoerr "Error creating mount directory $mountDir!"
        exit 3
    fi
else
    echo "Mount directory $mountDir exists. Unmounting for sure"
    umount $mountDir #for sure
fi


updateDir=$mountDir"/vmgalva"
updateDirAll=$updateDir"/*"
updatePath=$updateDir"/vmgalva"


# Mount
echo "Mounting $driveDir to $mountDir"
echo $rootPass | sudo -S mount $driveDir $mountDir

# Check for correct mounting
if [ ! -d $updateDir ]
then
    echoerr "$updateDir not exist. Probably wrong mount"
    echo $rootPass | sudo -S umount $mountDir
    exit 4
fi


# Check for update file in mounted dir
if [ ! -f $updatePath ]
then
    echoerr "Update file does not exists $updatePath!"
    exit 5
fi


# Kill vmgalva process to copy update over it
killall vmgalva

result=`\cp -fR $updateDirAll ./`
if [ ! $result == 0 ]
then
    echoerr "Error copy $updatePath to current directory!"
    exit 6
fi

# make executable
chmod a+x ./vmgalva

# Reboot to load new version
# reboot
