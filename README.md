# **snc-low-level**

Firmware source code for controlling peripherals in SNC low-level systems. The low-level systems are made with STM32F103xx.

## **1. Setup**

You need to install STM32CubeIDE first [here](https://www.st.com/en/development-tools/stm32cubeide.html). The version used to develop this source code is 1.19.0, but you might use the latest version available. If it is somehow corrupted, please back to the aforementioned version.

### **1.1. Installation**

After installed, open the STM32CubeIDE and then go to `File` -> `Open Projects from File System...`. Put the path to the cloned repository in the `Import source:` and proceed with `Finish` button.

If read properly, the **snc-low-level** project will appear on the `Project Explorer` or `Workspace` box **with blue IDE icon on the left side of the "snc-low-level"**.

Otherwise, there is something missing from the project and you need to regenerate the project using the `.ioc` file (usually the `.mxproject`, `.cproject`, `.project`, `snc-low-level Debug.launch`, or `STM32F401CCUX_FLASH.ld` files).

### **1.2. Typical Problem**

The typical problem, whether there is an error in the project or the code generation is not working when changes are made from .ioc file, this is typically caused by you are not yet logged in to the myST. To connect, go to `Help` -> `STM32Cube updates` -> `Connection to myST`.

### **1.3. Configuration**

There are currently only two parameters (on private definition in `Core/Src/main.c`) to configure before compiling this project:

1. `DEVICE_ID`: Use `0x0` for USB-CAN. Use `0x1` - `0x7` for sensors. The existing system implements:
    * `0x1` for base, 
    * `0x2` for swing, 
    * `0x3` for boom, 
    * `0x4` for arm, and 
    * `0x5` for bucket.

2. `SENSOR_TYPE`: Use `0x0` for inclinometer, `0x1` for compass, and `0x2` to disable.
