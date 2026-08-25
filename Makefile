KERNEL_DIR := /lib/modules/$(shell uname -r)/build

obj-m += mychardev.o

all:
	make -C $(KERNEL_DIR) M=$(PWD) modules

clean:
	make -C $(KERNEL_DIR) M=$(PWD) clean

load:
	sudo insmod mychardev.ko

unload:
	sudo rmmod mychardev

logs:
	sudo dmesg | tail -20
