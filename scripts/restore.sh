#!/bin/bash
waitkey() { echo "Press any key to continue..."; read -n 1 key; }
echoerr() { echo "*** Error:$@" 1>&2; waitkey; }

# Check for root password argument
if [ $# -le 1 ]
then
   echoerr "Usage:$0 [store|restore] [root password] <path to drive>"
   exit 1
fi

cmd=$1
rootPass=$2
mountDir="/mnt/update"
appName="vmgalva"
oldAppName="vmgalva_old"

cd ~/vmgalva
echo "Current dir is $PWD"

echo "-------------------------"
echo "vmFalva version"| tr '\n' ' '
cat "./version"
echo ''
echo "-------------------------"


# If not specified drive path - use /dev/sdc1 by default
if [ $# -ge 3 ]
then
    driveDir=$3
else
    # pick last block device
    driveDir="/dev/"`lsblk -o KNAME | tail -1`
fi    

# Test drive path for existence (-b is for block device)
if [ ! -b $driveDir ]
then
    echoerr "Drive $driveDir does not exists!"
    exit 2
else
    echo "Drive is: $driveDir"
fi

# If not mount dir - create one
if [ ! -d $mountDir ] 
then
    echo "Creating mount directory $mountDir"
    echo $rootPass | sudo -S mkdir $mountDir

    if [ ! -d $mountDir ]
    then
        echoerr "Error creating mount directory $mountDir!"
        exit 3
    fi
else
    echo "Mount directory $mountDir exists. Unmounting for sure"
    echo $rootPass | sudo -S umount $mountDir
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
    echoerr "$updateDir not exist. Wrong mount or flash drive not inserted. Unmounting for sure..."
    echo $rootPass | sudo -S umount $mountDir
    exit 4
fi


# Check for update file in mounted dir
if [ ! -f $updatePath ]
then
    echoerr "Update file does not exists $updatePath!"
    exit 5
fi

#store current as an old version
mv $appName $oldAppName

echo "Copying $updateDirAll to $PWD"
result=`cp -f $updateDirAll ./`
if [ ! $result == 0 ]
then
    echoerr "Error copy $updatePath to current directory!"
    exit 6
fi

# make executable
chmod a+x $appName

echo "Unmounting $mountDir"
echo $rootPass | sudo -S umount $mountDir

echo "Successful updated!"
echo ""
echo "~~~~~~~~~~~~~~~~~~~"
echo "        Menu"
echo "~~~~~~~~~~~~~~~~~~~"
echo "   a: Again update"
echo "   r: Rebooting"
echo "   q: Quit and run a terminal"
echo "   <any other key>: Start vmGalva again"
echo ""

waitkey

# Show a menu
if [ $key == "a" ]
then
    echo "Again updating..."
    ./update.sh $1
elif [ $key == "r" ]
then
    echo "Rebooting..."
    echo $rootPass | sudo -S shutdown -r now
elif [ $key == "q" ]
then
    echo "Running terminal..."
    x-window-terminal
else
    echo "Starting vmgalva again..."
    ./vmgalva
fi
