[[IIC_PROTOCOL]]
# external signal
![[Pasted image 20261202171814.png]]
![[Pasted image 20261202171829.png]]
# CLK
**clock source: perclk_clk_root (module_clk)66Mhz**
**The minimum frequency of the module clock should be
12.8 MHz for Fast mode to achieve 400-kbps operation.**
==I2C clock Frequency = (PERCLK_ROOT frequency)/(division factor corresponding
to IFDR)==
# Functional description
**After a reset, the I2C defaults to Slave Receive operations.**
[[Handshaking]]
[[Peripheral bus accesses]]
## Interrupt
One byte transfer is completed (the interrupt is set at the falling edge of the ninth
clock).
An address is received that matches its own specific address in Slave Receive mode.
Arbitration is lost.
## Byte Oder
==The block only supports the Little-Endian mode.==
# Code Edit Guide
## Hardware Principle
Pin_Selection:
![[Pasted image 20261202201218.png]]
```c
IOMUXC_SetPinMux(IOMUXC_UART4_RX_DATA_I2C1_SDA, 0);
IOMUXC_SetPinConfig(IOMUXC_UART4_RX_DATA_I2C1_SDA, 0x1B8B0);
IOMUXC_SetPinMux(IOMUXC_UART4_TX_DATA_I2C1_SCL, 0);
IOMUXC_SetPinConfig(IOMUXC_UART4_TX_DATA_I2C1_SCL, 0x1B8B0);
```

Slave_Device:AP3216C
It is a sensor launched by Dunnan Technology, which supports ambient light intensity (ALS), proximity distance (PS) and infrared intensity (IR).  Three environmental parameter detection.
![[Pasted image 20261202210032.png]]
![[Pasted image 20261202210057.png]]

## Initialization
==🔵1.Set the data sampling rate (I2C_IFDR[IC]) to obtain SCL frequency from the system
bus clock.
2.Update the address in the (I2C_IADR) to define its slave address (address can range
from 0 to 0x7f).
3.Set the I2C enable bit (I2C_I2CR[IEN]) to enable the I2C bus interface system.
4.Modify the bits in the I2C_I2CR to select Master/Slave mode, Transmit/Receive
mode, and Interrupt-Enable or not.==
## Register Configure
### I2Cx_IADR:
- **bit7_1: Slave address in Slave_Mode**

### I2Cx_IFDR:
 - **bit5_1:**
	 - **The I2C_IFDR provides a programmable prescaler to configure the clock for bit-rate selection.**
![[Pasted image 20261202210346.png]]

### I2Cx_I2CR:
- **bit7:**
	- **enable I2C. Resetting the bit generates an internal reset to the block.**
- **bit6:** 
	- **I2C Interrupt enable
		- **0: I2C interrupts are disabled, ==🔴but the status flag I2C_I2SR continues to be set when an Interrupt condition occurs.==
		- **1: I2C interrupts are enabled.
- **bit5:
	- **Master/Slave mode select bit.
		- **0: Slave mode.
		- **1: Master mode
- **bit4:
	- **Transmit/Receive mode select bit.
		- **0: Receive
		- **1: Tranmit
- **bit3:
	- **Transmit acknowledge enable.
		- **0: with ACK
		- **1: no ACK
- bit2:
	- **Repeat start signal:
		- **0: no repeat
		- **1: with repeat
```c
void I2C_init(void)
{
	I2C1->I2CR = 0U;
	I2C1->IFDR = (0x15 << 0);
	I2C1->I2SR = 0;
	ENABLE_I2C();
}

#define ENABLE_I2C() \
do{I2C1->I2CR |= (1U << 7);}while(0)

#define DISABLE_I2C() \
do{I2C1->I2CR &= ~(1U << 7);}while(0)

#define I2C_SET_MASTER_MODE() \
do{I2C1->I2CR |= (1U << 5);}while(0)

#define I2C_SET_SLAVE_MODE() \
do{I2C1->I2CR &= ~(1U << 5);}while(0)

#define I2C_SET_TRANSMIT() \
do{I2C1->I2CR |= (1U << 4);}while(0)

#define I2C_SET_RECEIVE() \
do{I2C1->I2CR &= ~(1U << 4);}while(0)

#define I2C_CLR_IT_FLAG() \
do{I2C1->I2SR &= ~(1U << 1);}while(0)
```
### I2C_I2SR
- **bit7:
	- **Data transferring bit.
		- **0: Transfer is in progress.
		- **1: Transfer is complete.
- **bit6:
	- **I2C addressed as a slave bit. Slave mode
		- **0: Not addressed
		- **1: Addressed as a slave.
- **bit5:
	- **I2C bus busy bit.
		- **0: Bus is idle.
		- **1: Bus is busy
- **bit4:
	- **Arbitration lost. Set by hardware in the following circumstances (IAL must be cleared by software bywriting a "0" to it at the start of the interrupt service routine):
		I2Cn_SDA input samples low when the master drives high during an address or data-transmit cycle.
		I2Cn_SDA input samples low when the master drives high during the acknowledge bit of a data-
		receive cycle.
		For the above two cases, the bit is set at the falling edge of the ninth I2Cn_SCL clock during the ACK
		cycle.
		A Start cycle is attempted when the bus is busy.
		A Repeated Start cycle is requested in Slave mode.
		A Stop condition is detected when the master did not request it.
		==🔴**NOTE: Software cannot set the bit.==
		- **0: No arbitration lost.
		- **1: Arbitration is lost.
- **bit2:
	- **Slave Mode:
	- **==🟠call add with 0/1
		- **0: Slave receive, master writing to slave
		- **1: Slave transmit, master reading from slave
- **bit1:
	- **Interrupt flag:
	- **I2C interrupt. Must be cleared by the software by writing a "0" to it in the interrupt routine.==🔴NOTE: The software cannot set the bit.==
- **bit0:
	- **Received acknowledge.
		- **0: recieved
		- **1: no ACK
### I2Cx_I2DR
- **bit7_0:
	- **Data Byte. Holds the last data byte received or the next data byte to be transferred. Software writes the next data byte to be transmitted or reads the data byte received.
```c
int8_t I2C_send_byte(uint8_t data)
{
	I2C_SET_TRANSMIT();
	I2C_CLR_IT_FLAG();
	I2C1->I2DR = data;
	while(（(I2C1->I2SR >> 1) & 1U）== 0U)
	{
		I2C_CLR_IT_FLAG();
		if(((I2C1->I2SR >> 4) & 1U)== 1U)
		{
			I2C1->I2SR &= ~(1U << 4);
			return -1;
		}
		if(((I2C1->I2SR >> 0) & 1U) == 1U)return -2;
	}
	I2C1->I2SR = 0U;
	return 0;
}

uint8_t I2C_receive_byte(uint8_t ack)
{
	if(ack)I2C1->I2CR &= ~(1U << 3);
	else I2C1->I2CR |= (1U << 3);
	I2C_CLEAR_IT_FLAG();
	I2C_SET_RECEIVE();
	uint8_t data = (uint8_t)I2C1->I2DR; // dummy read
	while((I2C1->I2SR & (1U << 1)) == 0);
	data = (uint8_t)I2C1->I2DR;
	I2C_CLEAR_IT_FLAG();
	return data;
}
```

![[Pasted image 20261203120045.png]]
