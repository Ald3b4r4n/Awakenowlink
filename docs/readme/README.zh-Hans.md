# Awakenowlink

[Português](../../README.md) · [English](README.en.md) · [Español](README.es.md) · **简体中文** · [日本語](README.ja.md) · [Deutsch](README.de.md) · [한국어](README.ko.md)

《塞尔达传说 织梦岛》（*The Legend of Zelda: Link's Awakening*，Nintendo Switch）的非官方 Android ARM64 移植版。游戏在你自己的设备上重新编译并原生运行。APK 包含启动器和运行时。游玩时请使用从你自己的游戏中提取的文件。

Awakenowlink 基于 Peiikai 的 [LAS Recomp](https://github.com/peiikai/LASRecomp)，该项目现名为 ReAwakening。 <!-- old-name-ok --> 它扩展了原项目，尤其是[作弊功能](#与原项目的不同之处)。

[**下载最新 APK**](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)

![迷宫中的林克，屏幕上显示触控按键](../screenshots/gameplay.webp)

## 与原项目的不同之处

重新编译、运行时和 Android 版的基础均来自原项目。Awakenowlink 新增了：

- **作弊**
  - 无限心可阻挡伤害；原项目则是在受击后补满。
  - 二段跳和 *Moon Jump*，可使用屏幕按钮或手柄的 **ZL**。
  - 在游戏 1.0.0 版中可瞬间完成剑的蓄力。
  - 按名称或 ID 搜索道具，并直接添加到物品栏。
  - 调整卢比数量，一键补充弹药。
  - 面板分为玩家、战斗、移动和物品栏，并可进入存档编辑。
- **画面。** 新增 FSR 1 EASU 选项，放大画面时不进行额外的锐化处理；还可在 FPS 旁显示电池温度和发热状态。
- **界面。** 启动器拥有专属美术和动画，游戏内菜单针对 Android 重新设计，菜单不透明度可调。
- **文件设置。** 可恢复 1.0.0 版 RomFS 中缺失的 `build_info.txt`。

## 截图

| 游戏内菜单 | 读取存档 |
|---|---|
| ![显示在游戏上方的菜单栏](../screenshots/menu.webp) | ![读取存档画面](../screenshots/load-file.png) |
| **作弊：移动** | **作弊：物品栏** |
| ![二段跳、Moon Jump 和同伴](../screenshots/cheats-movement.png) | ![搜索和添加道具](../screenshots/cheats-inventory.png) |

## 在 Android 上安装

**要求：** Android 11 或更高版本、带有 Vulkan 1.3 驱动的 ARM64 设备，以及用于复制文件和编译游戏的可用空间。启动器支持游戏 **1.0.0**、**1.0.1** 和 **1.1.0** 版。

### 1. 下载并安装 APK

打开 [GitHub 上的最新版本](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)。在 **Assets** 中下载 `Awakenowlink-<版本>-arm64.apk`，然后在手机上打开。如果 Android 提示，请允许打开该 APK 的应用（例如浏览器或文件管理器）进行安装，并确认。

### 2. 复制游戏文件

在手机上新建名为 **Awakenowlink** 的文件夹，例如放在**文档**中。将提取出的 `exefs` 和 `romfs` 文件夹及其全部内容复制进去，两者必须来自同一游戏版本。启动器使用这两个已提取的文件夹。

```text
文档/
└── Awakenowlink/
    ├── exefs/
    └── romfs/
```

### 3. 选择文件夹并设置游戏

1. 打开 Awakenowlink。如果**系统**（*System*）画面尚未打开，请在主画面点按**设置游戏文件**（*Set up game files*）。
2. 点按**游戏文件文件夹**（*Game files folder*）。
3. 打开同时显示 `exefs` 和 `romfs` 的 **Awakenowlink** 文件夹，然后点按**使用此文件夹**（*Use this folder*）。如果 Android 提示，请确认访问权限。
4. 返回启动器，点按**设置游戏文件**（*Set up game files*）。等待应用复制并检查文件，然后在设备上编译游戏。首次设置可能需要几分钟。
5. 完成后返回主画面，点按**游玩**（*Play*）。你可以使用触控按键，也可以使用连接到手机的手柄。

### 如果设置失败

- **无法选择文件夹。** 打开 **Awakenowlink** 子文件夹，直到同时看到这两个文件夹。如果 Android 禁止访问该位置，请将 **Awakenowlink** 文件夹移到**文档**中，然后重新选择。
- **文件不完整。** 检查 `exefs` 和 `romfs` 的内容是否来自同一游戏版本，以及是否已完整复制到手机。修正手机上的源文件夹后，再次运行**设置游戏文件**。
- **1.0.0 版显示 3836 个文件中只有 3835 个。** 请更新到 Awakenowlink 0.2.2 或更高版本。如果导入的副本中仍有有效的 `exefs/build_info.txt`，应用会尝试恢复缺失的文件。如果错误依旧，请将原始提取内容中 RomFS 的 `build_info.txt` 复制到手机的 `romfs` 文件夹，然后重新设置。

## 更新

启动器会在打开时检查新的稳定版。要手动检查，请在启动器中打开 **Check for updates**。有更新时，请在 Android 中确认安装。你也可以从 GitHub 下载最新的公开 APK，覆盖安装到旧版本上，以保留存档和设置。

## 画面和作弊

- **画面。** 打开**设置 → 画面**，可调整动态分辨率、FPS 目标、双线性滤镜、FSR 1 EASU、完整 FSR 1 和 SMAA 抗锯齿。
- **作弊。** 读取存档后，在游戏内菜单中打开**作弊**（*Cheats*）。面板提供无限心、卢比调整、道具搜索和添加、无限弹药，以及游戏 1.0.0 版中的剑瞬间蓄力。要使用二段跳，请先用洛克鸟的羽毛（*Roc's Feather*）跳起，再点按屏幕上的 **Jump** 或按手柄的 **ZL**。要使用 *Moon Jump*，请按住 **Jump** 或 **ZL** 上升，没有羽毛也可以。

## 操作和菜单

- 在**设置 → 触控 → 显示**中，使用 **Opacity** 将触控按键的不透明度调整为 15% 至 100%，使用 **Menu opacity** 将游戏内菜单调整为 50% 至 100%。数值越低，游戏画面越清楚可见。
- 使用屏幕上方的铅笔可移动按钮并调整大小。方向控制会保留在设置中选择的模拟或数字模式。
- 载入游戏后，打开**作弊 → 存档编辑**可编辑当前存档。传送功能仍位于**传送**中。
- Android 0.2.6 版会启动原版流程。旧的 Randomizer 存档单独保存，无法在此版本中打开。

## 编译和发布

在 Windows 上，脚本会在 `dist/` 中生成使用公开美术素材的已签名 APK。编译完成后，脚本会清理中间文件，文件夹中只保留新生成的 APK。要编译个性化版本，请将 `AWAKENOWLINK_ART_DIR` 明确设为本地美术素材文件夹。该 APK 的后缀为 `-personal-arm64.apk`。请参阅 [Android 编译指南](../android.md)和[项目原创美术素材](../../android/artwork)。

推送 `vMAJOR.MINOR.PATCH` 格式的标签会触发已签名 APK 的编译、验证和发布。凭据保存在仓库的 Secrets 中。更新必须使用相同的签名证书。

## 致谢和许可证

Awakenowlink 由 [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n) 开发。

基于 Peiikai 的 [LAS Recomp](https://github.com/peiikai/LASRecomp)，以 MIT 许可证发布。 <!-- old-name-ok -->

请参阅[完整致谢](../../CREDITS.md)、[许可证](../../LICENSE)和[第三方声明](../../THIRD-PARTY-NOTICES.txt)。
