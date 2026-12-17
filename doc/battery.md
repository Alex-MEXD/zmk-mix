# MIX USB 电量读取

接收器使用 mix_dongle 的 DFU ZIP，左右手用各自的 UF2。正常升级保留配对，不用 settings_reset。
可先只升级接收器。旧左右手通过 Bluetooth Battery Service 提供百分比，右手靠 Cirque 输入特征识别。
两侧都升级后，左右手各自通过加密连接报告侧别、估算百分比和电压。旧固件不提供电压。
本版把第 1 层 B 设为 Battery Check，已保存的 Studio 自定义键位仍可覆盖固件默认值。

在 Windows 上重新插入接收器，唤醒两侧，双击 scripts/MIX-Battery.cmd。
如果通过 GitHub 下载的脚本被 Windows 标记为外部文件，请先核对来源与代码，再按本机策略处理。
接收器有两个串口，工具会先等待电量端口主动发出 MIXBAT1 READY，收到后才发送八位查询号。
Studio 使用另一个端口。首次查询建议先断开 Studio，以便确认各自的 COM 号。
如果接着两个接收器，请先只保留目标设备。

机器读取可在 Windows PowerShell 中运行以下命令。

```powershell
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\scripts\Read-MixBattery.ps1 -Json
```

返回最近一次 ZMK 采样值。活动时通常每 60 秒更新，刚唤醒或拔掉充电线可等一分钟复查。
百分比由电压估算。充电、负载和主控型号都会影响估算。预计闪灯仅根据读数计算，不检测灯光。
没有收到数据时不会用 0% 代替。旧固件的标准电量服务不提供采样时间或有效性标记。
若只有一个串口，确认是否刷入本版接收器固件，并拔插检查 Windows 设备管理器。
若旧版左右手无法识别，升级对应 UF2 再试。不要仅因查询失败就清除配对。

回退时可使用原配套固件。仓库提交 02acf34 保留电量灯和原键位，不含 USB 读数功能。
