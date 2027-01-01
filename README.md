<h2 align="center">🖥️ 我的 Qt 工程</h2>

<div align="center">
  <a href="https://github.com/daitcl/Qt-demo/blob/main/LICENSE"><img src="https://img.shields.io/badge/License-MIT-yellow?style=flat-square" alt="MIT许可证"></a>
  <a href="https://www.daitcc.top"><img src="https://img.shields.io/badge/个人主页-daitcc.top-blue?style=flat-square" alt="个人主页"></a>
  <a href="https://blog.csdn.net/qq_39538318" target="_blank"><img src="https://img.shields.io/badge/CSDN-博客-red?logo=csdn" /></a>
  <a href="https://ifdian.net/a/daitcc" target="_blank"><img src="https://img.shields.io/badge/爱发电-赞助-946ce6?logo=afdian" /></a>
</div>

这是我个人开发的 Qt 工程集合。后续会持续增加新的工程。

### 📁 已有工程

| 工程名称 | 教程地址 | 简介 |
|---------|----------|------|
| [serialport](./serialport) | https://www.daitcc.top/posts/13725773/ | 线程安全的串口通信管理库，将串口操作封装在工作线程中，实现串口通信与界面逻辑完全分离，对外提供简洁的 SerialManager 接口。 |
| [QtSerial](./QtSerial) | https://www.daitcc.top/topics/qt5-serial/ | Qt 5 串口上位机（QtSerial）：基于 Qt Widgets + QSerialPort 的串口助手，支持串口枚举与参数配置、文本/HEX 收发、编码转换、时间戳与定时发送。系列教程共 7 篇。 |

### 🛠️ 构建环境

各工程的详细依赖与构建步骤见对应目录下的 README：

- **[serialport](./serialport/README.md)**：Qt 6.7+（含 Qt SerialPort 模块）、支持 C++17 的编译器，CMake 3.16+ 或 qmake。
- **[QtSerial](./QtSerial/README.md)**：Qt 5.12–5.15 或 Qt 6（Qt 6 额外需要 Qt 5 Compatibility Module）、含 Qt SerialPort 模块、支持 C++17 的编译器，qmake 或 CMake 3.16+ 均可构建。

### 📄 许可证

> 本项目基于 [MIT License](./LICENSE) 开源。
> 
> - 英文原文：[`LICENSE`](./LICENSE)
> - 中文参考译文：[`LICENSE.zh-CN.md`](./LICENSE.zh-CN.md)
>
> **补充说明**：本许可仅适用于本仓库中的软件代码及其相关文档，不延伸至任何
> 第三方软件、服务或依赖。第三方组件遵循其各自的许可协议。
>

### 🔗 来找我

- **CSDN**：[daitcl的博客](https://blog.csdn.net/qq_39538318) — csdn、技术文章和教程
- **GitHub**：[@daitcl](https://github.com/daitcl) —  个人代码仓库（**gitee/gitcode**同名同步）
- **爱发电**：[爱发电主页](https://ifdian.net/a/daitcc) — 欢迎支持、分享或合作
- **个人主页**：[daitcc.top](https://www.daitcc.top) — 个人主页、技术文章和教程
- **邮箱**：daitcctop@163.com — 欢迎交流、指正或闲聊
- **微信公众号**：扫一扫下方二维码，关注公众号获取更新推送  
  <img src="https://raw.gitcode.com/daitcl/picgo/raw/main/wechat_qrcode.jpg" alt="微信公众号二维码" width="150" />

### ☕ 支持与鼓励

>
> 如果代码对你有所启发，或者单纯想请我喝杯咖啡，可以通过下方的 **爱发电** 或者 **支付宝/微信赞赏码** 来支持我创作。每一份鼓励都是我持续创作的动力。
>

- **爱发电**：[赞助作者](https://ifdian.net/a/daitcc) — 点击链接即可支持  
  <img src="https://raw.gitcode.com/daitcl/picgo/raw/main/ifdian.png" alt="爱发电" width="150" />
  
- **支付宝赞赏**：扫一扫下方二维码  
  <img src="https://raw.gitcode.com/daitcl/picgo/raw/main/alipay.png" alt="支付宝收款码" width="150" />      

- **微信赞赏**：扫一扫下方二维码  
  <img src="https://raw.gitcode.com/daitcl/picgo/raw/main/wechatpay.png" alt="微信赞赏码" width="150" />

>
>“独行快，众行远。” 感谢你的每一次阅读、点赞和分享。  
>期待在技术道路上，与你并肩前行。