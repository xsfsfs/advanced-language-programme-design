# advanced-language-programme-design

高级语言程序设计作业仓库。

## ex01: HelloWorld

编译程序：

```bash
gcc ex01/hello_world.c -o ex01/hello_world
```

运行程序：

```bash
./ex01/hello_world
```

当前功能：

- 输出 `Hello, World!`
- 使用 `fgets` 读取键盘输入
- 显示输出键盘输入内容

## lab01: ESP32 LED 闪烁

基于 ESP-IDF 框架的 C 语言实现，板载 LED 每隔 1 秒闪烁一次，并通过串口打印 `Hello ESP32!`。

文件：

- [lab01/CMakeLists.txt](lab01/CMakeLists.txt)
- [lab01/main/lab01.c](lab01/main/lab01.c)

编译与烧录（需安装 ESP-IDF 环境）：

```bash
cd lab01
idf.py build
idf.py -p <PORT> flash monitor
```

实验结果：

- LED 闪烁运行结果见 [lab01/4377629e49f34451435f0e299f49130f.jpg](lab01/4377629e49f34451435f0e299f49130f.jpg)
- 串口打印结果见 [lab01/702d2664ead67228eacf2ebbfd279aeb.jpg](lab01/702d2664ead67228eacf2ebbfd279aeb.jpg)

## More Arduino labs and assignments

- [lab02](lab02/README.md): Arduino LED blink and SOS examples.
- [lab03](lab03/README.md): ESP32 LED breathing examples.
- [ex02](ex02/README.md): 1Hz LED blink using `millis()`.
- [ex03](ex03/README.md): SOS LED message using `millis()` with result media.
