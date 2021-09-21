#!/bin/bash

CNORM='\033[0m'
CERR='\033[0;31m'
COK='\033[0;32m'
CTITLE='\033[0;33m'
CWAIT='\033[0;34m'

waitkey() { printf ${CWAIT}"Press any key to continue...${CNORM}\n"; read -n 1 key; printf "\n"; }
echoerr() { printf ${CERR}"*** Error:$@\n${CNORM}" 1>&2; waitkey; }

# Check for root password argument
if [ $# == 0 ]
then
   echoerr "Usage:$0 [root password] <path to drive>"
   exit 1
fi

rootPass=$1
mountDir="/mnt/update"
appName="vmgalva"
appNameOld="vmgalva_old"
cplName="Arduino.ino.hex"
cplNameOld="Arduino.ino.hex_old"

cd ~/vmgalva
echo "Current dir is $PWD"

printf "${CTITLE}"
echo "-------------------------"
printf "vmFalva version "
cat ./version
printf "\n-------------------------\n"
printf "${CNORM}"


# If not specified drive path - use /dev/sdc1 by default
if [ $# -ge 2 ]
then
    driveDir=$2
else
    # pick last block device
    driveDir="/dev/"`lsblk -o KNAME | grep sd* | tail -1`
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
updateVersion=$updateDir"/version"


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

# Print version if version file available
if [ -f $updateVersion ]
then
    printf "${CTITLE}"
    echo "-------------------------"
    printf "vmFalva new version "
    cat $updateVersion
    printf "\n-------------------------\n"
    printf "${CNORM}"
else
    echo "Version file not available $updateVersion"
fi


# Kill vmgalva process to copy update over it
killall $appName

#remove old stored version
if [ ! -f $appNameOld ]
then
    rm $appNameOld
    echoerr "Old version removed"
fi

#store current as an old version
mv $appName $appNameOld


#remove cpl old stored version
if [ ! -f $cplNameOld ]
then
    rm $cplNameOld
    echoerr "Old CPL version removed"
fi

#store cpl current as an old version
mv $cplName $cplNameOld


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

printf "${COK}"
echo "Successful updated!"
printf "${CNORM}"

printf "${CTITLE}"
echo ""
echo "~~~~~~~~~~~~~~~~~~~"
echo "        Menu"
echo "~~~~~~~~~~~~~~~~~~~"
echo "   a: Again update"
echo "   f: Flash on the controller"
echo "   r: Rebooting"
echo "   q: Quit and run a terminal"
echo "   <any other key>: Start vmGalva again"
echo ""
printf "${CNORM}"

waitkey

# Show a menu
if [ $key == "a" ]
then
    echo "Again updating..."
    ./update.sh $1
elif [ $key == "f" ]
then
    printf "${COK}"
    echo "Connect the controller with a USB cable..."
    waitkey

    if [ ! -f "avrdude" ]
    then
        echoerr "avrdude not in the current path!"
        exit 7
    fi

    if [ ! -f "avrdude.conf" ]
    then
        echoerr "avrdude.conf not in the current path!"
        exit 8
    fi

    if [ ! -f "Arduino.ino.hex" ]
        then
        echoerr "Arduino.ino.hex. not in the current path!"
        exit 9
    fi

    if [ ! -c "/dev/ttyACM0" ]
    then
        echoerr "Arduino port (/dev/ttyACM0| not exist! Check connection with the controller!"
        exit 10
    fi


    echo "Opening  Arduino port for writing..."
    echo $rootPass | sudo chmod 777 /dev/ttyACM0

    ./avrdude -C./avrdude.conf -v -patmega2560 -cwiring -P/dev/ttyACM0 -b115200 -D -U./Arduino.ino.hex

    ./vmgalva&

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
    ./vmgalva&
fi
