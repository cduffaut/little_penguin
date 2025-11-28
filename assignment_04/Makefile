obj-m += main.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

install:
	sudo cp main.ko /lib/modules/$(shell uname -r)/kernel/drivers/usb/
	sudo depmod -a
