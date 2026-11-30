ifneq ($(KERNELRELEASE),)
	obj-m := hello.o
	ccflags-y += -g
else
	ARCH ?= arm
	CROSS_COMPILE ?= arm-linux-gnueabihf-
	KDIR ?= $(HOME)/bbb_workspace/linux
	PWD := $(shell pwd)

default:
	$(MAKE) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) -C $(KDIR) M=$(PWD) clean
endif
