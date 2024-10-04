################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.c \
../Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.c 

OBJS += \
./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.o \
./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.o 

C_DEPS += \
./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.d \
./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.c Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.c Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lamik-20-VL53L0X_API_VL53L0X-2f-platform-2f-src

clean-Drivers-2f-lamik-20-VL53L0X_API_VL53L0X-2f-platform-2f-src:
	-$(RM) ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform.su ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/platform/src/vl53l0x_platform_log.su

.PHONY: clean-Drivers-2f-lamik-20-VL53L0X_API_VL53L0X-2f-platform-2f-src

