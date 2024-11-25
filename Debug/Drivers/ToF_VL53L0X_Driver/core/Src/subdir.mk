################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.c \
../Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.c \
../Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.c \
../Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.c \
../Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.c 

OBJS += \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.o \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.o \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.o \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.o \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.o 

C_DEPS += \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.d \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.d \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.d \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.d \
./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/ToF_VL53L0X_Driver/core/Src/%.o Drivers/ToF_VL53L0X_Driver/core/Src/%.su Drivers/ToF_VL53L0X_Driver/core/Src/%.cyclo: ../Drivers/ToF_VL53L0X_Driver/core/Src/%.c Drivers/ToF_VL53L0X_Driver/core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-ToF_VL53L0X_Driver-2f-core-2f-Src

clean-Drivers-2f-ToF_VL53L0X_Driver-2f-core-2f-Src:
	-$(RM) ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.cyclo ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.d ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.o ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api.su ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.cyclo ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.d ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.o ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_calibration.su ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.cyclo ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.d ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.o ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_core.su ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.cyclo ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.d ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.o ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_ranging.su ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.cyclo ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.d ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.o ./Drivers/ToF_VL53L0X_Driver/core/Src/vl53l0x_api_strings.su

.PHONY: clean-Drivers-2f-ToF_VL53L0X_Driver-2f-core-2f-Src

