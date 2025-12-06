################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Startup/startup_stm32f303retx.s 

OBJS += \
./common/ThirdParty/Core/Startup/startup_stm32f303retx.o 

S_DEPS += \
./common/ThirdParty/Core/Startup/startup_stm32f303retx.d 


# Each subdirectory must supply rules for building sources it contributes
common/ThirdParty/Core/Startup/startup_stm32f303retx.o: C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/Core/Startup/startup_stm32f303retx.s common/ThirdParty/Core/Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m4 -g3 -DDEBUG -c -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/Config" -I"C:/Users/ahmet/Desktop/FreeRTOS/FreeRTOS_Workspace/common/ThirdParty/SEGGER/SEGGER" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-common-2f-ThirdParty-2f-Core-2f-Startup

clean-common-2f-ThirdParty-2f-Core-2f-Startup:
	-$(RM) ./common/ThirdParty/Core/Startup/startup_stm32f303retx.d ./common/ThirdParty/Core/Startup/startup_stm32f303retx.o

.PHONY: clean-common-2f-ThirdParty-2f-Core-2f-Startup

