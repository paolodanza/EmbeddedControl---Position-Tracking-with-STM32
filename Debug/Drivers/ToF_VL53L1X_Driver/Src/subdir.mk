################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.c \
../Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.c \
../Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.c 

OBJS += \
./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.o \
./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.o \
./Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.o 

C_DEPS += \
./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.d \
./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.d \
./Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/ToF_VL53L1X_Driver/Src/%.o Drivers/ToF_VL53L1X_Driver/Src/%.su Drivers/ToF_VL53L1X_Driver/Src/%.cyclo: ../Drivers/ToF_VL53L1X_Driver/Src/%.c Drivers/ToF_VL53L1X_Driver/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-ToF_VL53L1X_Driver-2f-Src

clean-Drivers-2f-ToF_VL53L1X_Driver-2f-Src:
	-$(RM) ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.cyclo ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.d ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.o ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_api.su ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.cyclo ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.d ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.o ./Drivers/ToF_VL53L1X_Driver/Src/VL53L1X_calibration.su ./Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.cyclo ./Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.d ./Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.o ./Drivers/ToF_VL53L1X_Driver/Src/vl53l1_platform.su

.PHONY: clean-Drivers-2f-ToF_VL53L1X_Driver-2f-Src

