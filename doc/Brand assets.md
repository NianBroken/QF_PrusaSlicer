# OLEYA 标识资源

`resources/icons/OLEYA.svg` 和 `resources/icons/OLEYA.png` 保存原始标识。派生资源在缩放时使用完整的正方形画布，保留原图比例、留白、文字和注册商标符号。白底用于深色界面、系统图标和安装页面。配置向导的背景标识使用带透明通道的 PNG。

| 位置 | 资源与引用 |
| --- | --- |
| 项目说明页 | README 加载 `QinfenPPS.png` |
| Windows 程序、任务栏、标题栏 | 两个 RC 模板分别嵌入 `QinfenPPS.ico` 和 `QinfenPPS-gcodeviewer.ico`。主窗口从对应的程序文件读取图标 |
| Windows 文件关联 | Windows 文件类型的 `DefaultIcon` 引用对应程序的内嵌图标 |
| Windows 安装包、卸载器、快捷方式和应用列表 | NSIS 模板引用主程序 ICO 和安装页面位图。快捷方式和应用列表引用安装后的程序 |
| 启动画面 | 主程序和查看器分别加载 `splashscreen.jpg` 和 `splashscreen-gcodepreview.jpg`，状态和版本文字显示在相邻区域 |
| 顶栏、键盘快捷键、关于、系统信息和提示窗口 | 根据应用模式加载 `QinfenPPS.svg` 或 `QinfenPPS-gcodeviewer.svg`。PNG 用于直接读取位图的界面 |
| 首次配置向导 | `QinfenPPS_192px_transparent.png` |
| macOS 应用、程序坞和文档 | 应用属性清单读取 `QinfenPPS.icns`、`stl.icns`、`gcode.icns` 和 `bgcode.icns`。程序坞按模式加载带 `-mac_128px` 后缀的 PNG |
| Linux 应用启动器、窗口和桌面集成 | 桌面文件使用两个现有图标标识。安装规则与桌面集成分别使用匹配的 PNG |

打印机预设的型号图片和构建板纹理用于识别设备。Prusa Connect、Printables 和其他集成中的标识用于识别对应服务。版权和许可文本记录上游作者及依赖来源。

## 生成和核对

使用 Python 和 Pillow，在项目根目录运行。

```powershell
python -X utf8 build-utils/generate_brand_assets.py
python -X utf8 build-utils/generate_brand_assets.py --check
```

## 打包 Windows x64

完成带图形界面与 STEP 支持的 Visual Studio x64 Release 构建后，在 PowerShell 7 中调用打包入口。构建目录应含有 CMake 生成的安装脚本，依赖目录应为 CMake 的依赖构建目录。入口使用已安装的 CMake、NSIS、7-Zip 和 Visual Studio x64 运行库工具。安装程序检测并按需静默部署系统级 Visual C++ x64 运行库。

```powershell
pwsh -File build-utils/package_windows.ps1 `
  -BuildDirectory $buildDirectory `
  -DependencyDirectory $dependencyDirectory `
  -OutputDirectory $outputDirectory
```

每次打包生成独立输出目录，包含安装包、暂存文件 SHA-256 清单、安装包完整性核验日志和校验值。安装程序的默认位置为系统的 `Program Files\勤奋PPS系统`。重装前通过 Windows 应用设置卸载现有版本。
