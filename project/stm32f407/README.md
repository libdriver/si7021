### 1. Chip

#### 1.1 Chip Info

Chip Name: STM32F407ZGT6.

Extern Oscillator: 8MHz.

UART Pin: TX/RX PA9/PA10.

IIC Pin: SCL/SDA PB8/PB9.

### 2. Development and Debugging

#### 2.1 Integrated Development Environment

LibDriver provides both Keil and IAR integrated development environment projects.

MDK is the Keil ARM project and your Keil version must be 5 or higher.Keil ARM project needs STMicroelectronics STM32F4 Series Device Family Pack and you can download from https://www.keil.com/dd2/stmicroelectronics/stm32f407zgtx.

EW is the IAR ARM project and your IAR version must be 9 or higher.

#### 2.2 Serial Port Parameter

Baud Rate: 115200.

Data Bits : 8.

Stop Bits: 1.

Parity: None.

Flow Control: None.

#### 2.3 Serial Port Assistant

We use '\n' to wrap lines.If your serial port assistant displays exceptions (e.g. the displayed content does not divide lines), please modify the configuration of your serial port assistant or replace one that supports '\n' parsing.

### 3. SI7021

#### 3.1 Command Instruction

1. Show si7021 chip and driver information.

   ```shell
   si7021 (-i | --information)
   ```

2. Show si7021 help.

   ```shell
   si7021 (-h | --help)
   ```

3. Show si7021 pin connections of the current board.

   ```shell
   si7021 (-p | --port)
   ```

4. Run si7021 register test.

    ```shell
    si7021 (-t reg | --test=reg)
    ```

5. Run si7021 read test, num means test times.

    ```shell
    si7021 (-t read | --test=read) [--times=<num>]
    ```

6. Run si7021 read function, num means test times.

   ```shell
   si7021 (-e read | --example=read) [--times=<num>]
   ```

#### 3.2 Command Example

```shell
si7021 -i

si7021: chip is Silicon Labs SI7021.
si7021: manufacturer is Silicon Labs.
si7021: interface is IIC.
si7021: driver version is 1.0.
si7021: min supply voltage is 1.9V.
si7021: max supply voltage is 3.6V.
si7021: max current is 94.20mA.
si7021: max temperature is 85.0C.
si7021: min temperature is -40.0C.
```

```shell
si7021 -p

si7021: SCL connected to GPIOB PIN8.
si7021: SDA connected to GPIOB PIN9.
```

```shell
si7021 -t reg

si7021: chip is Silicon Labs SI7021.
si7021: manufacturer is Silicon Labs.
si7021: interface is IIC.
si7021: driver version is 1.0.
si7021: min supply voltage is 1.9V.
si7021: max supply voltage is 3.6V.
si7021: max current is 94.20mA.
si7021: max temperature is 85.0C.
si7021: min temperature is -40.0C.
si7021: start register test.
si7021: si7021_set_mode/si7021_get_mode test.
si7021: set hold master mode.
si7021: check mode ok.
si7021: set no hold master mode.
si7021: check mode ok.
si7021: si7021_set_heater_current/si7021_get_heater_current test.
si7021: set heater current 13.
si7021: check heater current ok.
si7021: si7021_set_resolution/si7021_get_resolution test.
si7021: set resolution rh 12bit temp 14bit.
si7021: check resolution ok.
si7021: set resolution rh 8bit temp 12bit.
si7021: check resolution ok.
si7021: set resolution rh 10bit temp 13bit.
si7021: check resolution ok.
si7021: set resolution rh 11bit temp 11bit.
si7021: check resolution ok.
si7021: si7021_set_heater/si7021_get_heater test.
si7021: enable heater.
si7021: check heater ok.
si7021: disable heater.
si7021: check heater ok.
si7021: si7021_get_vdd_status test.
si7021: vdd status is ok.
si7021: si7021_get_firmware_revision test.
si7021: firmware revision is 0x02.
si7021: si7021_get_serial_number test.
si7021: serial number is 0x69 0x05 0xA7 0x2D 0x15 0xFF 0xFF 0xFF.
si7021: si7021_soft_reset test.
si7021: check soft reset ok.
si7021: si7021_heater_current_convert_to_register/si7021_heater_current_convert_to_data test.
si7021: set heater current 57.0mA.
si7021: check heater current 51.8mA.
si7021: finish register test.
```

```shell
si7021 -t read --times=3

si7021: chip is Silicon Labs SI7021.
si7021: manufacturer is Silicon Labs.
si7021: interface is IIC.
si7021: driver version is 1.0.
si7021: min supply voltage is 1.9V.
si7021: max supply voltage is 3.6V.
si7021: max current is 94.20mA.
si7021: max temperature is 85.0C.
si7021: min temperature is -40.0C.
si7021: start read test.
si7021: hold master mode test.
si7021: set rh 12bit temp 14bit.
si7021: temperature is 31.36C, humidity is 15.65%.
si7021: only temperature is 31.35C.
si7021: temperature is 31.36C, humidity is 15.60%.
si7021: only temperature is 31.38C.
si7021: temperature is 31.36C, humidity is 15.60%.
si7021: only temperature is 31.37C.
si7021: set rh 8bit temp 12bit.
si7021: temperature is 31.38C, humidity is 15.56%.
si7021: only temperature is 31.40C.
si7021: temperature is 31.33C, humidity is 15.49%.
si7021: only temperature is 31.39C.
si7021: temperature is 31.38C, humidity is 15.52%.
si7021: only temperature is 31.38C.
si7021: set rh 10bit temp 13bit.
si7021: temperature is 31.37C, humidity is 15.56%.
si7021: only temperature is 31.38C.
si7021: temperature is 31.38C, humidity is 15.56%.
si7021: only temperature is 31.36C.
si7021: temperature is 31.35C, humidity is 15.51%.
si7021: only temperature is 31.37C.
si7021: set rh 11bit temp 11bit.
si7021: temperature is 31.38C, humidity is 15.56%.
si7021: only temperature is 31.34C.
si7021: temperature is 31.33C, humidity is 15.55%.
si7021: only temperature is 31.34C.
si7021: temperature is 31.36C, humidity is 15.56%.
si7021: only temperature is 31.38C.
si7021: no hold master mode test.
si7021: set rh 12bit temp 14bit.
si7021: temperature is 31.37C, humidity is 15.58%.
si7021: only temperature is 31.37C.
si7021: temperature is 31.37C, humidity is 15.56%.
si7021: only temperature is 31.39C.
si7021: temperature is 31.39C, humidity is 15.58%.
si7021: only temperature is 31.37C.
si7021: set rh 8bit temp 12bit.
si7021: temperature is 31.40C, humidity is 15.48%.
si7021: only temperature is 31.35C.
si7021: temperature is 31.35C, humidity is 15.44%.
si7021: only temperature is 31.40C.
si7021: temperature is 31.40C, humidity is 15.50%.
si7021: only temperature is 31.37C.
si7021: set rh 10bit temp 13bit.
si7021: temperature is 31.40C, humidity is 15.51%.
si7021: only temperature is 31.39C.
si7021: temperature is 31.40C, humidity is 15.50%.
si7021: only temperature is 31.37C.
si7021: temperature is 31.36C, humidity is 15.49%.
si7021: only temperature is 31.37C.
si7021: set rh 11bit temp 11bit.
si7021: temperature is 31.39C, humidity is 15.56%.
si7021: only temperature is 31.31C.
si7021: temperature is 31.35C, humidity is 15.53%.
si7021: only temperature is 31.36C.
si7021: temperature is 31.36C, humidity is 15.53%.
si7021: only temperature is 31.36C.
si7021: finish read test.
```

```shell
si7021 -e read --times=3

si7021: 1/3.
si7021: temperature is 31.40C.
si7021: humidity is 15.82%.
si7021: 2/3.
si7021: temperature is 31.39C.
si7021: humidity is 15.84%.
si7021: 3/3.
si7021: temperature is 31.38C.
si7021: humidity is 15.83%.
```

```shell
si7021 -h

Usage:
  si7021 (-i | --information)
  si7021 (-h | --help)
  si7021 (-p | --port)
  si7021 (-t reg | --test=reg)
  si7021 (-t read | --test=read) [--times=<num>]
  si7021 (-e read | --example=read) [--times=<num>]

Options:
  -e <read>, --example=<read>    Run the driver example.
  -h, --help                     Show the help.
  -i, --information              Show the chip information.
  -p, --port                     Display the pin connections of the current board.
  -t <reg | read>, --test=<reg | read>
                                 Run the driver test.
      --times=<num>              Set the running times.([default: 3])
```

