obj-m += dev_plan9.o

all:
	make -C /lib/modules/6.17.0_1+/build M=$(PWD) modules

clean:
	make -C /lib/modules/6.17.0_1+/build M=$(PWD) clean
