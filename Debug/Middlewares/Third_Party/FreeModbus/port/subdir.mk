################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/Third_Party/FreeModbus/port/portevent.c \
../Middlewares/Third_Party/FreeModbus/port/portserial.c \
../Middlewares/Third_Party/FreeModbus/port/porttcp.c \
../Middlewares/Third_Party/FreeModbus/port/porttimer.c 

OBJS += \
./Middlewares/Third_Party/FreeModbus/port/portevent.o \
./Middlewares/Third_Party/FreeModbus/port/portserial.o \
./Middlewares/Third_Party/FreeModbus/port/porttcp.o \
./Middlewares/Third_Party/FreeModbus/port/porttimer.o 

C_DEPS += \
./Middlewares/Third_Party/FreeModbus/port/portevent.d \
./Middlewares/Third_Party/FreeModbus/port/portserial.d \
./Middlewares/Third_Party/FreeModbus/port/porttcp.d \
./Middlewares/Third_Party/FreeModbus/port/porttimer.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/Third_Party/FreeModbus/port/%.o Middlewares/Third_Party/FreeModbus/port/%.su Middlewares/Third_Party/FreeModbus/port/%.cyclo: ../Middlewares/Third_Party/FreeModbus/port/%.c Middlewares/Third_Party/FreeModbus/port/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F429xx -c -I../Core/Inc -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/rtu" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/port" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/include" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/Functions" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/tcp" -I../LWIP/App -I../LWIP/Target -I../Middlewares/Third_Party/LwIP/src/include -I../Middlewares/Third_Party/LwIP/system -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Middlewares/Third_Party/LwIP/src/include/netif/ppp -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Middlewares/Third_Party/LwIP/src/include/lwip -I../Middlewares/Third_Party/LwIP/src/include/lwip/apps -I../Middlewares/Third_Party/LwIP/src/include/lwip/priv -I../Middlewares/Third_Party/LwIP/src/include/lwip/prot -I../Middlewares/Third_Party/LwIP/src/include/netif -I../Middlewares/Third_Party/LwIP/src/include/compat/posix -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/arpa -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/net -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/sys -I../Middlewares/Third_Party/LwIP/src/include/compat/stdc -I../Middlewares/Third_Party/LwIP/system/arch -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-Third_Party-2f-FreeModbus-2f-port

clean-Middlewares-2f-Third_Party-2f-FreeModbus-2f-port:
	-$(RM) ./Middlewares/Third_Party/FreeModbus/port/portevent.cyclo ./Middlewares/Third_Party/FreeModbus/port/portevent.d ./Middlewares/Third_Party/FreeModbus/port/portevent.o ./Middlewares/Third_Party/FreeModbus/port/portevent.su ./Middlewares/Third_Party/FreeModbus/port/portserial.cyclo ./Middlewares/Third_Party/FreeModbus/port/portserial.d ./Middlewares/Third_Party/FreeModbus/port/portserial.o ./Middlewares/Third_Party/FreeModbus/port/portserial.su ./Middlewares/Third_Party/FreeModbus/port/porttcp.cyclo ./Middlewares/Third_Party/FreeModbus/port/porttcp.d ./Middlewares/Third_Party/FreeModbus/port/porttcp.o ./Middlewares/Third_Party/FreeModbus/port/porttcp.su ./Middlewares/Third_Party/FreeModbus/port/porttimer.cyclo ./Middlewares/Third_Party/FreeModbus/port/porttimer.d ./Middlewares/Third_Party/FreeModbus/port/porttimer.o ./Middlewares/Third_Party/FreeModbus/port/porttimer.su

.PHONY: clean-Middlewares-2f-Third_Party-2f-FreeModbus-2f-port

