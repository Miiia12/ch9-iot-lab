# 点灯工程使用说明

## 1. 放置代码

把 `led_blink/` 目录整体复制到 OpenHarmony 源码的 sample 目录：

**BearPi 官方工程（OpenHarmony 1.0.1）**

```bash
cp -r led_blink applications/BearPi/BearPi-HM_Nano/sample/
```

**OpenHarmony 3.x wifi-iot 工程**

```bash
cp -r led_blink applications/sample/wifi-iot/app/
```

## 2. 注册组件

编辑同级目录的 `BUILD.gn`，把 `features` 改成只编译点灯工程：

```gn
import("//build/lite/config/component/lite_component.gni")

lite_component("sample") {
  features = [
    "led_blink:led_blink",
  ]
}
```

如果 `lite_component` 的名称是 `app`，保持原名称，只替换 `features` 的内容。

## 3. 编译

在 OpenHarmony 根目录执行：

```bash
hb set          # 选择 BearPi-HM Nano 对应的产品
hb build -f     # 全量编译
```

首次编译时间较长。编译成功后，固件通常位于：

```
out/hispark_pegasus/wifiiot_hispark_pegasus/
```

找到 `Hi3861_wifiiot_app_allinone.bin`（不同版本文件名可能不同）。

## 4. 烧录

1. 用支持数据传输的 USB 线连接开发板与电脑；
2. 按板卡说明进入烧录模式（常见为按住复位键再上电/复位）；
3. 在 DevEco Device Tool 中选择串口与固件，执行烧录；
4. 烧录完成后复位运行。

## 5. 观察现象

打开串口助手，波特率 `115200`，复位开发板：

```
[led] task started, gpio=2, period=500000 us
[led] level=1
[led] level=0
...
```

LED 应以约 1 s 周期闪烁（亮 500 ms、灭 500 ms）。

## 6. 改一行代码

把 `BLINK_PERIOD_US` 从 `500000` 改为 `1000000`，重新编译烧录，LED 闪烁明显变慢。

## 7. 常见问题

| 现象 | 处理 |
| --- | --- |
| 编译提示找不到 hi_gpio.h | 检查 `BUILD.gn` 的 include_dirs，或在产品配置中确认已包含 iot_hardware 组件 |
| LED 不亮 | 确认 GPIO2 与原理图一致；若低电平点亮，交换 LED_ON/LED_OFF |
| 串口无输出 | 确认波特率 115200、串口选择正确、烧录后已复位 |
| 烧录失败 | 重新进入烧录模式，关闭占用串口的软件，降低烧录波特率 |
