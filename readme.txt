How to install on Kubuntu 18.04 (Plasma 5):

1. Apply splash images in res directory
2. Make new user with admin (so can power off)




Flash arduino binary file to controller
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Arduino verbose:
/home/ijh/arduino-1.8.15/hardware/tools/avr/bin/avrdude -C/home/ijh/arduino-1.8.15/hardware/tools/avr/etc/avrdude.conf -v -patmega2560 -cwiring -P/dev/ttyACM0 -b115200 -D -Uflash:w:/tmp/arduino_build_608313/Arduino.ino.hex:i


Uploading to the hardware command
$arduino-cli upload --port /dev/ttyACM0 -fqbn "arduino:avr:mega:cpu=atmega2560" Arduino.ino.hex


Working solution
/home/ijh/arduino-1.8.15/hardware/tools/avr/bin/avrdude -C/home/ijh/arduino-1.8.15/hardware/tools/avr/etc/avrdude.conf -v -patmega2560 -cwiring -P/dev/ttyACM0 -b115200 -D -U ./Arduino.ino.hex

Trying to minimize it, but copy avrdude and the conf file
./avrdude -C./avrdude.conf -v -patmega2560 -cwiring -P/dev/ttyACM0 -b115200 -D -U./Arduino.ino.hex
