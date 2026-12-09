# WheelGuard - host tests + ARM Cortex-M0+ build of the application modules
CC_HOST ?= gcc
CC_ARM  ?= arm-none-eabi-gcc
CFLAGS  = -std=c99 -Wall -Wextra -Werror -Iinclude
ARMFLAGS = -mcpu=cortex-m0plus -mthumb -Os -ffunction-sections -fdata-sections
VARIANT ?= Release
SRC = src/wheel_speed.c src/abs_logic.c

test:
	$(CC_HOST) $(CFLAGS) --coverage $(SRC) tests/test_main.c -o build/host_tests
	./build/host_tests

arm:
	mkdir -p build/$(VARIANT)
	$(CC_ARM) $(CFLAGS) $(ARMFLAGS) $(if $(filter Debug,$(VARIANT)),-g -O0 -DDEBUG,) -c src/wheel_speed.c -o build/$(VARIANT)/wheel_speed.o
	$(CC_ARM) $(CFLAGS) $(ARMFLAGS) $(if $(filter Debug,$(VARIANT)),-g -O0 -DDEBUG,) -c src/abs_logic.c -o build/$(VARIANT)/abs_logic.o
	arm-none-eabi-ar rcs build/$(VARIANT)/libwheelguard.a build/$(VARIANT)/*.o
	arm-none-eabi-size build/$(VARIANT)/*.o

misra:
	cppcheck --addon=misra --enable=warning,style --error-exitcode=1 --inline-suppr -Iinclude src/

$(shell mkdir -p build)
.PHONY: test arm misra
