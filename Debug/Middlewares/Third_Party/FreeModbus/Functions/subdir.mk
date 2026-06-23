################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.c \
../Middlewares/Third_Party/FreeModbus/Functions/mbutils.c 

OBJS += \
./Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.o \
./Middlewares/Third_Party/FreeModbus/Functions/mbutils.o 

C_DEPS += \
./Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.d \
./Middlewares/Third_Party/FreeModbus/Functions/mbutils.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/Third_Party/FreeModbus/Functions/%.o Middlewares/Third_Party/FreeModbus/Functions/%.su Middlewares/Third_Party/FreeModbus/Functions/%.cyclo: ../Middlewares/Third_Party/FreeModbus/Functions/%.c Middlewares/Third_Party/FreeModbus/Functions/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F429xx -c -I../Core/Inc -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/rtu" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/port" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/include" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/Functions" -I"C:/TCP_IP_POC_final/Middlewares/Third_Party/FreeModbus/tcp" -I../LWIP/App -I../LWIP/Target -I../Middlewares/Third_Party/LwIP/src/include -I../Middlewares/Third_Party/LwIP/system -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Middlewares/Third_Party/LwIP/src/include/netif/ppp -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Middlewares/Third_Party/LwIP/src/include/lwip -I../Middlewares/Third_Party/LwIP/src/include/lwip/apps -I../Middlewares/Third_Party/LwIP/src/include/lwip/priv -I../Middlewares/Third_Party/LwIP/src/include/lwip/prot -I../Middlewares/Third_Party/LwIP/src/include/netif -I../Middlewares/Third_Party/LwIP/src/include/compat/posix -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/arpa -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/net -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/sys -I../Middlewares/Third_Party/LwIP/src/include/compat/stdc -I../Middlewares/Third_Party/LwIP/system/arch -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-Third_Party-2f-FreeModbus-2f-Functions

clean-Middlewares-2f-Third_Party-2f-FreeModbus-2f-Functions:
	-$(RM) ./Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfunccoils.su ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdiag.su ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncdisc.su ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncfile.su ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncholding.su ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncinput.su ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.d ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.o ./Middlewares/Third_Party/FreeModbus/Functions/mbfuncother.su ./Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.d ./Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.o ./Middlewares/Third_Party/FreeModbus/Functions/mbreg_cb.su ./Middlewares/Third_Party/FreeModbus/Functions/mbutils.cyclo ./Middlewares/Third_Party/FreeModbus/Functions/mbutils.d ./Middlewares/Third_Party/FreeModbus/Functions/mbutils.o ./Middlewares/Third_Party/FreeModbus/Functions/mbutils.su

.PHONY: clean-Middlewares-2f-Third_Party-2f-FreeModbus-2f-Functions

