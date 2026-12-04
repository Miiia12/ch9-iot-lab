# 第9章环境搭建与点灯实验

本仓库保存 BearPi-HM Nano 第9章实验的设备代码和 OpenHarmony 构建注册配置。完整 SDK、工具链、固件、密码及运行数据不纳入版本控制。

## 目录

- `device/led_blink/`：实际编译使用的点灯源码及其 BUILD.gn。
- `integration/app.BUILD.gn`：SDK 中父级 app/BUILD.gn 的副本，用于注册点灯组件。

## 构建环境

- Ubuntu 20.04，OpenHarmony 3.0 LTS 发布源码。
- GN 1717，Ninja 1.9.0，RISC-V GCC 7.3.0，hb 0.4.3。
- 产品配置：hisilicon / wifiiot_hispark_pegasus。

## 接入与编译

1. 将本仓库的 `device/led_blink` 整体复制到 SDK 的 `applications/sample/wifi-iot/app/`。
2. 对照 `integration/app.BUILD.gn`，将 SDK 父级 app/BUILD.gn 中的 features 设置为 `led_blink:led_blink`。保留当前 SDK 的组件名称和必要配置，不盲目覆盖其他 SDK 版本的整个文件。
3. 加载已配置的工具链环境，在 SDK 根目录执行 `hb set` 和 `hb build -f`。
4. 固件通常为 `out/hispark_pegasus/wifiiot_hispark_pegasus/Hi3861_wifiiot_app_allinone.bin`。
5. 用课程要求的设备烧录工具写入开发板，复位后以 115200 波特率观察串口。

## 验证要求

检查启动行、组内自定义打印、连续 level 日志及 LED 现象。BLINK_PERIOD_US 是每次电平翻转后的等待微秒数；设置为 1000000 时，亮1秒、灭1秒，完整周期约2秒。

此点灯代码不包含 Wi-Fi/MQTT 上报。EMQX/MQTTX 发布订阅属于独立的平台验证任务；报告中的模拟数据应如实注明。

## 提交

代码提交号通过 `git rev-parse HEAD` 获取，写入实验报告。编译截图、烧录截图、串口日志、10秒视频、MQTT验证及协议草案按课程要求另外提交。仓库中的说明不替代真实运行证据。
