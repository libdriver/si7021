### 1. Board

#### 1.1 Board Info

Board Name: Raspberry Pi 4B.

IIC Pin: SCL/SDA GPIO3/GPIO2.

### 2. Install

#### 2.1 Dependencies

Install the necessary dependencies.

```shell
sudo apt-get install libgpiod-dev pkg-config cmake -y
```

#### 2.2 Makefile

Build the project.

```shell
make
```

Install the project and this is optional.

```shell
sudo make install
```

Uninstall the project and this is optional.

```shell
sudo make uninstall
```

#### 2.3 CMake

Build the project.

```shell
mkdir build && cd build 
cmake .. 
make
```

Install the project and this is optional.

```shell
sudo make install
```

Uninstall the project and this is optional.

```shell
sudo make uninstall
```

Test the project and this is optional.

```shell
make test
```

Find the compiled library in CMake. 

```cmake
find_package(si7021 REQUIRED)
```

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
./si7021 -i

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
./si7021 -p

si7021: SCL connected to GPIO3(BCM).
si7021: SDA connected to GPIO2(BCM).
```

```shell
./si7021 -t reg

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
si7021: set heater current 16.0mA.
si7021: check heater current 15.3mA.
si7021: finish register test.
```

```shell
./si7021 -t read --times=3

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
si7021: temperature is 32.24C, humidity is 17.49%.
si7021: only temperature is 32.28C.
si7021: temperature is 32.26C, humidity is 17.49%.
si7021: only temperature is 32.27C.
si7021: temperature is 32.24C, humidity is 17.49%.
si7021: only temperature is 32.25C.
si7021: set rh 8bit temp 12bit.
si7021: temperature is 32.24C, humidity is 17.41%.
si7021: only temperature is 32.20C.
si7021: temperature is 32.20C, humidity is 17.43%.
si7021: only temperature is 32.20C.
si7021: temperature is 32.22C, humidity is 17.43%.
si7021: only temperature is 32.17C.
si7021: set rh 10bit temp 13bit.
si7021: temperature is 32.19C, humidity is 17.44%.
si7021: only temperature is 32.20C.
si7021: temperature is 32.22C, humidity is 17.39%.
si7021: only temperature is 32.19C.
si7021: temperature is 32.15C, humidity is 17.34%.
si7021: only temperature is 32.19C.
si7021: set rh 11bit temp 11bit.
si7021: temperature is 32.09C, humidity is 17.32%.
si7021: only temperature is 32.22C.
si7021: temperature is 32.16C, humidity is 17.30%.
si7021: only temperature is 32.23C.
si7021: temperature is 32.12C, humidity is 17.25%.
si7021: only temperature is 32.13C.
si7021: finish read test.
```

```shell
./si7021 -e read --times=3

si7021: 1/3.
si7021: temperature is 31.98C.
si7021: humidity is 17.43%.
si7021: 2/3.
si7021: temperature is 31.97C.
si7021: humidity is 17.35%.
si7021: 3/3.
si7021: temperature is 31.94C.
si7021: humidity is 17.28%.
```

```shell
./si7021 -h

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
