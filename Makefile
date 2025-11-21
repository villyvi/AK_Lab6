 ifneq ($(KERNELRELEASE),)

 obj-m := helloworld.o
 ccflags-y += -g
 else
 KDIR ?= /lib/modules/`uname -r`/build
 PWD := $(shell pwd)
 default:
 clean:
 endif