################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.c \
../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.c \
../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.c \
../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.c \
../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.c 

OBJS += \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.o \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.o \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.o \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.o \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.o 

C_DEPS += \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.d \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.d \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.d \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.d \
./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.c Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/core/src/vl53l0x_api.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.c Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.c Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.c Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.o: ../Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.c Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"Drivers/lamik VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lamik-20-VL53L0X_API_VL53L0X-2f-core-2f-src

clean-Drivers-2f-lamik-20-VL53L0X_API_VL53L0X-2f-core-2f-src:
	-$(RM) ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api.su ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_calibration.su ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_core.su ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_ranging.su ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.cyclo ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.d ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.o ./Drivers/lamik\ VL53L0X_API_VL53L0X/core/src/vl53l0x_api_strings.su

.PHONY: clean-Drivers-2f-lamik-20-VL53L0X_API_VL53L0X-2f-core-2f-src

