################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.c \
../Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.c 

OBJS += \
./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.o \
./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.o 

C_DEPS += \
./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.d \
./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/ToF_VL53L0X_Driver/platform/Src/%.o Drivers/ToF_VL53L0X_Driver/platform/Src/%.su Drivers/ToF_VL53L0X_Driver/platform/Src/%.cyclo: ../Drivers/ToF_VL53L0X_Driver/platform/Src/%.c Drivers/ToF_VL53L0X_Driver/platform/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-ToF_VL53L0X_Driver-2f-platform-2f-Src

clean-Drivers-2f-ToF_VL53L0X_Driver-2f-platform-2f-Src:
	-$(RM) ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.cyclo ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.d ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.o ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform.su ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.cyclo ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.d ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.o ./Drivers/ToF_VL53L0X_Driver/platform/Src/vl53l0x_platform_log.su

.PHONY: clean-Drivers-2f-ToF_VL53L0X_Driver-2f-platform-2f-Src

