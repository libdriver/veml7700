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

### 3. VEMLl7700

#### 3.1 Command Instruction

1. Show veml7700 chip and driver information.

   ```shell
   veml7700 (-i | --information)
   ```

2. Show veml7700 help.

   ```shell
   veml7700 (-h | --help)
   ```

3. Show veml7700 pin connections of the current board.

   ```shell
   veml7700 (-p | --port)
   ```

4. Run veml7700 register test.

   ```shell
   veml7700 (-t reg | --test=reg)
   ```

5. Run veml7700 read test, num means the test times.

   ```shell
   veml7700 (-t read | --test=read) [--times=<num>]
   ```

6. Run veml7700 interrupt test, dec means the threshold in dec format, num means the test times.

   ```shell
   veml7700 (-t int | --test=int) [--low-threshold=<dec>] [--high-threshold=<dec>] [--times=<num>]
   ```

7. Run veml7700 reading function, num means the read times.

   ```shell
   veml7700 (-e read | --example=read) [--auto-range=<0 | 1>] [--times=<num>]
   ```

8. Run veml7700 interrupt reading function, dec means the threshold in dec format, num means the read times.

   ```shell
   veml7700 (-e int | --example=int) [--low-threshold=<dec>] [--high-threshold=<dec>] [--times=<num>]
   ```

#### 3.2 Command Example

```shell
veml7700 -i

veml7700: chip is VISHAY VEML7700.
veml7700: manufacturer is VISHAY.
veml7700: interface is IIC.
veml7700: driver version is 1.0.
veml7700: min supply voltage is 2.5V.
veml7700: max supply voltage is 3.6V.
veml7700: max current is 0.05mA.
veml7700: max temperature is 85.0C.
veml7700: min temperature is -25.0C.
```

```shell
veml7700 -p

veml7700: SCL connected to GPIOB PIN8.
veml7700: SDA connected to GPIOB PIN9.
```

```shell
veml7700 -t reg

veml7700: chip is VISHAY VEML7700.
veml7700: manufacturer is VISHAY.
veml7700: interface is IIC.
veml7700: driver version is 1.0.
veml7700: min supply voltage is 2.5V.
veml7700: max supply voltage is 3.6V.
veml7700: max current is 0.05mA.
veml7700: max temperature is 85.0C.
veml7700: min temperature is -25.0C.
veml7700: start register test.
veml7700: veml7700_set_auto_range/veml7700_get_auto_range test.
veml7700: enable auto range.
veml7700: check auto range ok.
veml7700: disable auto range.
veml7700: check auto range ok.
veml7700: veml7700_set_als_gain/veml7700_get_als_gain test.
veml7700: set als gain 1.
veml7700: check als gain ok.
veml7700: set als gain 2.
veml7700: check als gain ok.
veml7700: set als gain 1/8.
veml7700: check als gain ok.
veml7700: set als gain 1/4.
veml7700: check als gain ok.
veml7700: veml7700_set_als_gain/veml7700_get_als_gain test.
veml7700: set als integration time 25ms.
veml7700: check als integration time ok.
veml7700: set als integration time 50ms.
veml7700: check als integration time ok.
veml7700: set als integration time 100ms.
veml7700: check als integration time ok.
veml7700: set als integration time 200ms.
veml7700: check als integration time ok.
veml7700: set als integration time 400ms.
veml7700: check als integration time ok.
veml7700: set als integration time 800ms.
veml7700: check als integration time ok.
veml7700: veml7700_set_als_persistence/veml7700_get_als_persistence test.
veml7700: set als persistence 1.
veml7700: check als persistence ok.
veml7700: set als persistence 2.
veml7700: check als persistence ok.
veml7700: set als persistence 4.
veml7700: check als persistence ok.
veml7700: set als persistence 8.
veml7700: check als persistence ok.
veml7700: veml7700_set_als_interrupt/veml7700_get_als_interrupt test.
veml7700: enable als interrupt.
veml7700: check als interrupt ok.
veml7700: disable als interrupt.
veml7700: check als interrupt ok.
veml7700: veml7700_set_als_mode/veml7700_get_als_mode test.
veml7700: set als mode power on.
veml7700: check als mode ok.
veml7700: set als mode shut down.
veml7700: check als mode ok.
veml7700: veml7700_set_power_saving_mode/veml7700_get_power_saving_mode test.
veml7700: set power saving mode1.
veml7700: check power saving mode1 ok.
veml7700: set power saving mode2.
veml7700: check power saving mode2 ok.
veml7700: set power saving mode3.
veml7700: check power saving mode3 ok.
veml7700: set power saving mode4.
veml7700: check power saving mode4 ok.
veml7700: veml7700_set_power_saving/veml7700_get_power_saving test.
veml7700: enable power saving.
veml7700: check power saving ok.
veml7700: disable power saving.
veml7700: check power saving ok.
veml7700: veml7700_set_als_high_threshold/veml7700_get_als_high_threshold test.
veml7700: set als high threshold 63223.
veml7700: check als high threshold ok.
veml7700: veml7700_set_als_low_threshold/veml7700_get_als_low_threshold test.
veml7700: set als low threshold 37707.
veml7700: check als low threshold ok.
veml7700: veml7700_get_interrupt_status test.
veml7700: low threshold is no.
veml7700: high threshold is no.
veml7700: finish register test.
```

```shell
veml7700 -t read --times=3

veml7700: chip is VISHAY VEML7700.
veml7700: manufacturer is VISHAY.
veml7700: interface is IIC.
veml7700: driver version is 1.0.
veml7700: min supply voltage is 2.5V.
veml7700: max supply voltage is 3.6V.
veml7700: max current is 0.05mA.
veml7700: max temperature is 85.0C.
veml7700: min temperature is -25.0C.
veml7700: start read test.
veml7700: normal reading.
veml7700: als is 289.10lux.
veml7700: white is 23499.
veml7700: als is 289.09lux.
veml7700: white is 23498.
veml7700: als is 289.03lux.
veml7700: white is 23498.
veml7700: power saving reading.
veml7700: als is 288.96lux.
veml7700: white is 23492.
veml7700: als is 289.07lux.
veml7700: white is 23495.
veml7700: als is 289.16lux.
veml7700: white is 23509.
veml7700: auto range reading.
veml7700: als gain is 1.
veml7700: als integration time is 400ms.
veml7700: als is 289.24lux.
veml7700: white is 23514.
veml7700: als gain is 1.
veml7700: als integration time is 400ms.
veml7700: als is 290.07lux.
veml7700: white is 23582.
veml7700: als gain is 1.
veml7700: als integration time is 400ms.
veml7700: als is 289.95lux.
veml7700: white is 23584.
veml7700: finish read test.
```

```shell
veml7700 -t int --low-threshold=1000 --high-threshold=3000 --times=3

veml7700: chip is VISHAY VEML7700.
veml7700: manufacturer is VISHAY.
veml7700: interface is IIC.
veml7700: driver version is 1.0.
veml7700: min supply voltage is 2.5V.
veml7700: max supply voltage is 3.6V.
veml7700: max current is 0.05mA.
veml7700: max temperature is 85.0C.
veml7700: min temperature is -25.0C.
veml7700: start interrupt test.
veml7700: find high threshold interrupt.
veml7700: als is 288.86lux.
veml7700: white is 23489.
veml7700: als is 289.45lux.
veml7700: white is 23542.
veml7700: als is 290.00lux.
veml7700: white is 23590.
veml7700: finish interrupt test.
```

```shell
veml7700 -e read --auto-range=1 --times=3

1/3.
288.93 lux.
23492 white raw.
2/3.
289.12 lux.
23498 white raw.
3/3.
289.17 lux.
23508 white raw.
```

```shell
veml7700 -e int --low-threshold=1000 --high-threshold=3000 --times=3

veml7700: find high threshold interrupt.
1/3.
289.75 lux.
23573 white raw.
2/3.
290.68 lux.
23636 white raw.
3/3.
290.65 lux.
23631 white raw.
```

```shell
veml7700 -h

Usage:
  veml7700 (-i | --information)
  veml7700 (-h | --help)
  veml7700 (-p | --port)
  veml7700 (-t reg | --test=reg)
  veml7700 (-t read | --test=read) [--times=<num>]
  veml7700 (-t int | --test=int) [--low-threshold=<dec>] [--high-threshold=<dec>] [--times=<num>]
  veml7700 (-e read | --example=read) [--auto-range=<0 | 1>] [--times=<num>]
  veml7700 (-e int | --example=int) [--low-threshold=<dec>] [--high-threshold=<dec>] [--times=<num>]

Options:
    --auto-range=<0 | 1>          Enable or disable the auto range.([default: 1])
  -e <read | int>, --example=<read | int>
                                  Run the driver example.
  -h, --help                      Show the help.
      --high-threshold=<dec>      Set the high threshold.([default: 3000])
  -i, --information               Show the chip information.
      --low-threshold=<dec>       Set the low threshold.([default: 1000])
  -p, --port                      Display the pin connections of the current board.
  -t <reg | read | int>, --test=<reg | read | int>
                                  Run the driver test.
      --times=<num>               Set the running times.([default: 3])
```

