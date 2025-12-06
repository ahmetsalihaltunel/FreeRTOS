################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/main.c \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/stm32f3xx_hal_msp.c \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.c \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/stm32f3xx_it.c \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/syscalls.c \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/sysmem.c \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/system_stm32f3xx.c 

OBJS += \
./common/ThirdParty/Core/Src/main.o \
./common/ThirdParty/Core/Src/stm32f3xx_hal_msp.o \
./common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.o \
./common/ThirdParty/Core/Src/stm32f3xx_it.o \
./common/ThirdParty/Core/Src/syscalls.o \
./common/ThirdParty/Core/Src/sysmem.o \
./common/ThirdParty/Core/Src/system_stm32f3xx.o 

C_DEPS += \
./common/ThirdParty/Core/Src/main.d \
./common/ThirdParty/Core/Src/stm32f3xx_hal_msp.d \
./common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.d \
./common/ThirdParty/Core/Src/stm32f3xx_it.d \
./common/ThirdParty/Core/Src/syscalls.d \
./common/ThirdParty/Core/Src/sysmem.d \
./common/ThirdParty/Core/Src/system_stm32f3xx.d 


# Each subdirectory must supply rules for building sources it contributes
common/ThirdParty/Core/Src/main.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/main.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
common/ThirdParty/Core/Src/stm32f3xx_hal_msp.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/stm32f3xx_hal_msp.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
common/ThirdParty/Core/Src/stm32f3xx_it.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/stm32f3xx_it.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
common/ThirdParty/Core/Src/syscalls.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/syscalls.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
common/ThirdParty/Core/Src/sysmem.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/sysmem.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
common/ThirdParty/Core/Src/system_stm32f3xx.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Src/system_stm32f3xx.c common/ThirdParty/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/include" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/OS" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-common-2f-ThirdParty-2f-Core-2f-Src

clean-common-2f-ThirdParty-2f-Core-2f-Src:
	-$(RM) ./common/ThirdParty/Core/Src/main.cyclo ./common/ThirdParty/Core/Src/main.d ./common/ThirdParty/Core/Src/main.o ./common/ThirdParty/Core/Src/main.su ./common/ThirdParty/Core/Src/stm32f3xx_hal_msp.cyclo ./common/ThirdParty/Core/Src/stm32f3xx_hal_msp.d ./common/ThirdParty/Core/Src/stm32f3xx_hal_msp.o ./common/ThirdParty/Core/Src/stm32f3xx_hal_msp.su ./common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.cyclo ./common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.d ./common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.o ./common/ThirdParty/Core/Src/stm32f3xx_hal_timebase_tim.su ./common/ThirdParty/Core/Src/stm32f3xx_it.cyclo ./common/ThirdParty/Core/Src/stm32f3xx_it.d ./common/ThirdParty/Core/Src/stm32f3xx_it.o ./common/ThirdParty/Core/Src/stm32f3xx_it.su ./common/ThirdParty/Core/Src/syscalls.cyclo ./common/ThirdParty/Core/Src/syscalls.d ./common/ThirdParty/Core/Src/syscalls.o ./common/ThirdParty/Core/Src/syscalls.su ./common/ThirdParty/Core/Src/sysmem.cyclo ./common/ThirdParty/Core/Src/sysmem.d ./common/ThirdParty/Core/Src/sysmem.o ./common/ThirdParty/Core/Src/sysmem.su ./common/ThirdParty/Core/Src/system_stm32f3xx.cyclo ./common/ThirdParty/Core/Src/system_stm32f3xx.d ./common/ThirdParty/Core/Src/system_stm32f3xx.o ./common/ThirdParty/Core/Src/system_stm32f3xx.su

.PHONY: clean-common-2f-ThirdParty-2f-Core-2f-Src

